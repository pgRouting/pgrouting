/*PGR-GNU*****************************************************************
File: lineGraphFull_driver.cpp

Generated with Template by:
Copyright (c) 2015-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2017 Anthony Nicola Tasca
Mail: atasca10 at gmail.com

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

#include "drivers/lineGraphFull_driver.hpp"

#include <sstream>
#include <deque>
#include <vector>
#include <string>
#include <utility>

#include "c_types/line_graph_full_rt.h"
#include "cpp_common/pgdata_getters.hpp"
#include "cpp_common/alloc.hpp"
#include "cpp_common/assert.hpp"

#include "lineGraph/lineGraphFull.hpp"
#include "cpp_common/linear_directed_graph.hpp"

#include "dijkstra/dijkstra.hpp"

namespace {

void get_turn_penalty_postgres_result(
        const std::vector<Line_graph_full_rt> &edge_result,
        Line_graph_full_rt* &return_tuples,
        size_t &sequence) {
    using pgrouting::pgr_alloc;
    return_tuples = pgr_alloc(edge_result.size(), return_tuples);

    for (const auto &edge : edge_result) {
        return_tuples[sequence] = {
            edge.id,
            edge.source,
            edge.target,
            edge.cost,
            edge.edge};
        sequence++;
    }
}

}  // namespace

namespace pgrouting {
namespace drivers {

void
do_lineGraphFull(
        const std::string &edges_sql,
        Line_graph_full_rt* &return_tuples,
        size_t &return_count,
        std::ostringstream &log,
        std::ostringstream &notice,
        std::ostringstream &err) {
    std::string hint = "";
    return_tuples = nullptr;
    return_count = 0;

    try {
        if (edges_sql.empty()) {
            err << "Empty edges SQL";
            return;
        }

        hint = edges_sql;
        auto edges = pgrouting::pgget::get_edges(edges_sql, true, false);
        if (edges.empty()) {
            notice << "No edges found";
            log << hint;
            return;
        }
        hint = "";

        pgrouting::DirectedGraph digraph;
        digraph.insert_edges_neg(edges);

        pgrouting::graph::Pgr_lineGraphFull<
            pgrouting::LinearDirectedGraph,
            pgrouting::Line_vertex,
            pgrouting::Basic_edge, true> line(digraph);

        auto line_graph_edges = line.get_postgres_results_directed();
        auto count = line_graph_edges.size();

        if (count == 0) {
            /* TODO change the notice message */
            notice <<
                "No paths found between start_vid and end_vid vertices";
        } else {
            size_t sequence = 0;

            get_turn_penalty_postgres_result(
                line_graph_edges,
                return_tuples,
                sequence);
            return_count = sequence;
        }
#if 1
        log << line.log.str() << "\n\n\n";
        log << line << "\n";
#endif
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
