/*PGR-GNU*****************************************************************
File: trspVia_withPoints_driver.cpp

Copyright (c) 2025-2026 pgRouting developers
Mail: project@pgrouting.org

Design of one process & driver file by
Copyright (c) 2025 Celia Virginia Vergara Castillo
Mail: vicky at erosion.dev

------

This program is free software; you can redistribute it and/or modify
it under the terms of the GNU General Public License as published by
the Free Software Foundation; either version 2 of the License, or
(at your option) any later version.

This program is distributed in the hope that it will be useful,
but WITHOUT ANY WARRANTY; without even the implied warranty of
MERCHANTABILITY or FITNESS FOR A PARTICULAR PURPOSE. See the
GNU General Public License for more details.

You should have received a copy of the GNU General Public License
along with this program; if not, write to the Free Software
Foundation, Inc., 51 Franklin Street, Fifth Floor, Boston, MA 02110-1301 USA.

 ********************************************************************PGR-GNU*/

#include "drivers/trsp/trspVia_withPoints_driver.h"

#include <sstream>
#include <deque>
#include <vector>
#include <algorithm>
#include <string>

#include "c_types/routes_t.h"
#include "cpp_common/restriction_t.hpp"
#include "cpp_common/pgdata_getters.hpp"
#include "cpp_common/combinations.hpp"

#include "cpp_common/to_postgres.hpp"
#include "cpp_common/assert.hpp"
#include "cpp_common/rule.hpp"

#include "dijkstra/dijkstraVia.hpp"
#include "trsp/trspHandler.hpp"
#include "withPoints/withPoints.hpp"

namespace {

/** @brief Orders results in terms of the via information */
void
post_process_trspvia(std::deque<pgrouting::Path> &paths, std::vector<int64_t> via) {
    using pgrouting::Path;
    for (auto &p : paths) {
        p.recalculate_agg_cost();
    }

    std::deque<Path> ordered_paths;
    auto u = via.front();
    bool skip = true;
    for (const auto &v : via) {
        if (skip) {
            skip = false; continue;
        }
        /*
         * look for the path (u,v)
         */
        auto path_ptr = std::find_if(
                paths.begin(), paths.end(),
                [&](const Path &path)
                {return (u == path.start_id()) && (v == path.end_id());});

        if (path_ptr == paths.end()) {
            /*
             * TODO path not found
             */
        } else {
            /* path was found */
            ordered_paths.push_back(*path_ptr);
            paths.erase(path_ptr);
        }
        u = v;
    }

    paths = ordered_paths;
}

}  // namespace

namespace pgrouting {
namespace drivers {

void
do_viaWithPoints(
        const std::string &edges_sql,
        const std::string &restrictions_sql,
        const std::string &points_sql,
        const std::string &edges_of_points_sql,
        ArrayType *viaArr,

        bool directed,
        bool strict,
        bool U_turn_on_edge,
        char driving_side,
        bool details,

        Which which,
        Routes_t* &return_tuples, size_t &return_count,

        std::ostringstream &log,
        std::ostringstream &notice,
        std::ostringstream &err) {
    using pgrouting::Path;
    using pgrouting::pgr_alloc;
    using pgrouting::to_pg_msg;
    using pgrouting::pgr_free;
    using pgrouting::pgget::get_intArray;
    using pgrouting::pgget::get_edges;
    using pgrouting::pgget::get_points;
    using pgrouting::to_postgres::get_viaRoute;
    using pgrouting::pgget::get_restrictions;
    using pgrouting::utilities::get_combinations;
    using pgrouting::trsp::Rule;
    using pgrouting::trsp::TrspHandler;

    std::string hint = "";

    try {
        if (edges_sql.empty()) {
            err << "Empty edges SQL";
            return;
        }

        auto via = get_intArray(viaArr, false);

        hint = points_sql;
        auto points = get_points(points_sql);

        hint = edges_of_points_sql;
        auto edges_of_points = get_edges(edges_of_points_sql, true, false);

        hint = edges_sql;
        auto edges = get_edges(edges_sql, true, false);
        hint = "";

        if (edges.size() + edges_of_points.size() == 0) {
            notice << "No edges found";
            log << edges_sql;
            return;
        }

        hint = restrictions_sql;
        auto restrictions = !restrictions_sql.empty()?
            get_restrictions(restrictions_sql) : std::vector<Restriction_t>();
        hint = "";

        /*
         * processing points
         */
        pgrouting::Pg_points_graph pg_graph(
                points, edges_of_points,
                true,
                driving_side,
                directed);

        if (pg_graph.has_error()) {
            log << pg_graph.get_log();
            err << pg_graph.get_error();
            return;
        }

        DirectedGraph digraph;
        UndirectedGraph undigraph;

        std::deque<Path> paths;
        if (directed) {
            digraph.insert_edges(edges);
            digraph.insert_edges(pg_graph.new_edges());
            pgrouting::dijkstraVia(
                    digraph,
                    via,
                    paths,
                    strict,
                    U_turn_on_edge,
                    log);
        } else {
            undigraph.insert_edges(edges);
            undigraph.insert_edges(pg_graph.new_edges());
            pgrouting::dijkstraVia(
                    undigraph,
                    via,
                    paths,
                    strict,
                    U_turn_on_edge,
                    log);
        }

        if (!details) {
            for (auto &path : paths) path = pg_graph.eliminate_details(path);
        }

        size_t count = count_tuples(paths);

        if (count == 0) {
            log << "No paths found";
            return;
        }

        /*
         * Exit with the current results when there are no restrictions
         */
        if (which == DIJKSTRAVIAWP || restrictions.empty()) {
            return_count = get_viaRoute(paths, &return_tuples);
            return;
        }

        std::vector<Rule> ruleList;
        for (const auto &r : restrictions) {
            if (r.via) ruleList.push_back(Rule(r));
        }
        hint = "";

        auto new_combinations = get_combinations(paths, ruleList);

        if (!new_combinations.empty()) {
            TrspHandler gdef(edges, pg_graph.new_edges(), directed, ruleList);
            auto new_paths = gdef.process(new_combinations);
            paths.insert(paths.end(), new_paths.begin(), new_paths.end());
        }
        post_process_trspvia(paths, via);

        if (!details) {
            for (auto &path : paths) path = pg_graph.eliminate_details(path);
        }

        if (return_count == 0) {
            log << "No paths found";
        }
    } catch (AssertFailedException &except) {
        err << except.what();
    } catch (const std::pair<std::string, std::string>& ex) {
        err << ex.first;
        log << ex.second;
    } catch (const std::string &ex) {
        err << ex;
        log << hint;
    } catch (std::exception &except) {
        err << except.what();
    } catch (...) {
        err << "Caught unknown exception!";
    }
}

}  // namespace drivers
}  // namespace pgrouting
