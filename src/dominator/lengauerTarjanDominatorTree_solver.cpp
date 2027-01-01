/*PGR-GNU*****************************************************************
File: lengauerTarjanDominatorTree_solver.hpp

Generated with Template by:
Copyright (c) 2016-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2020 Prakash Tiwari
Mail: 85prakash2017 at gmail.com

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

#include "dominator/lengauerTarjanDominatorTree_solver.hpp"

#include <vector>
#include <string>
#include <cstdint>
#include <algorithm>

#include <boost/graph/dominator_tree.hpp>

#include "cpp_common/interruption.hpp"
#include "c_types/ii_t_rt.h"


namespace pgrouting {
namespace functions {

std::vector<II_t_rt> lengauerTarjanDominatorTree(
        const pgrouting::DirectedGraph &graph,
        int64_t root
        ) {
    using V_i = pgrouting::DirectedGraph::V_i;

    std::vector<II_t_rt> results;
    if (!graph.has_vertex(root)) return results;
    std::vector<int64_t> idoms = std::vector<int64_t>(boost::num_vertices(graph.graph), -1);
    auto dominatorTree =
        make_iterator_property_map
        (idoms.begin(), boost::get(boost::vertex_index, graph.graph));

    CHECK_FOR_INTERRUPTS();

    try {
        boost::lengauer_tarjan_dominator_tree(graph.graph, graph.get_V(root), dominatorTree);
    } catch (boost::exception const& ex) {
        throw;
    } catch (std::exception &e) {
        throw;
    } catch (...) {
        throw std::make_pair(
                std::string("INTERNAL: something went wrong while calling boost::lengauer_tarjan_dominator_tree"),
                std::string(__PGR_PRETTY_FUNCTION__));;
    }

    V_i v, vend;
    for (boost::tie(v, vend) = vertices(graph.graph); v != vend; ++v) {
        int64_t vid = graph[*v].id;
        results.push_back({vid, (idoms[*v] != -1 ? (idoms[*v]+1) : 0)});
    }

    return results;
}

}  // namespace functions
}  // namespace pgrouting

