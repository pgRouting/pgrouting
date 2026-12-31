/*PGR-GNU*****************************************************************
File: lineGraph_driver.cpp

Generated with Template by:
Copyright (c) 2015-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2017 Vidhan Jain
Mail: vidhanj1307 at gmail.com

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

#include "drivers/lineGraph_driver.hpp"

#include <sstream>
#include <vector>
#include <string>

#include "bgraph/line_graph.hpp"
#include "bgraph/graph_to_edges.hpp"
#include "cpp_common/pgdata_getters.hpp"
#include "cpp_common/alloc.hpp"
#include "cpp_common/assert.hpp"
#include "cpp_common/base_graph.hpp"
#include "c_types/edge_rt.h"

namespace {

template<typename G>
std::vector<Edge_t> line_graph(const G& original, bool add_self_loop) {
    auto lg_result = pgrouting::b_g::line_graph(original.graph);

    return pgrouting::b_g::graph_to_existing_edges(lg_result, add_self_loop);
}

}  // namespace

namespace pgrouting {
namespace drivers {

void
do_lineGraph(
        const std::string &edges_sql,
        bool directed,

        Edge_rt *&return_tuples,
        size_t &return_count,

        std::ostringstream &log,
        std::ostringstream &notice,
        std::ostringstream &err) {
    std::string hint;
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
        hint.clear();

        std::vector<Edge_t> line_graph_edges;
        if (directed) {
            pgrouting::DirectedGraph ograph;
            ograph.insert_edges(edges);
            line_graph_edges = line_graph(ograph, directed);
        } else {
            pgrouting::UndirectedGraph ograph;
            ograph.insert_edges(edges);
            line_graph_edges = line_graph(ograph, directed);
        }

        if (line_graph_edges.empty()) {
            return;
        }

        size_t sequence = 0;
        return_tuples = pgr_alloc(line_graph_edges.size(), return_tuples);

        for (const auto &e : line_graph_edges) {
            auto rev_c = directed? e.reverse_cost : -1;
            return_tuples[sequence] = {e.id, e.source, e.target, e.cost, rev_c};
            sequence++;
        }
        return_count = sequence;
    } catch (AssertFailedException &except) {
        return_tuples = pgr_free(return_tuples);
        return_count = 0;
        err << except.what();
    } catch (const std::string &ex) {
        return_tuples = pgr_free(return_tuples);
        return_count = 0;
        err << ex;
        log << hint;
    } catch (std::exception &except) {
        return_tuples = pgr_free(return_tuples);
        return_count = 0;
        err << except.what();
    } catch (...) {
        return_tuples = pgr_free(return_tuples);
        return_count = 0;
        err << "Caught unknown exception!";
    }
}

}  // namespace drivers
}  // namespace pgrouting
