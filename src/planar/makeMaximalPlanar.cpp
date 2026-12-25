/*PGR-GNU*****************************************************************
File: makeMaximalPlanar.cpp

Copyright (c) 2026-2026 pgRouting developers
Mail: project@pgrouting.org

Copyright (c) 2026 Mohit Rawat
Mail: mohit25rawat at gmail.com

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

#include "planar/makeMaximalPlanar.hpp"

#include <algorithm>
#include <exception>
#include <map>
#include <string>
#include <utility>
#include <vector>
#include <cstddef>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/properties.hpp>
#include <boost/graph/graph_traits.hpp>
#include <boost/property_map/property_map.hpp>
#include <boost/graph/boyer_myrvold_planar_test.hpp>
#include <boost/graph/make_biconnected_planar.hpp>
#include <boost/graph/make_maximal_planar.hpp>

#include "c_types/ii_t_rt.h"
#include "cpp_common/base_graph.hpp"
#include "cpp_common/interruption.hpp"

namespace {

using G = pgrouting::UndirectedGraph;
using E = typename G::E;
using E_i = typename G::E_i;
typedef std::vector<typename boost::graph_traits<
    typename G::B_G>::edge_descriptor> vec_t;

/** @brief The query is being cancelled or the backend is being terminated */
class CancelException : public std::exception {};

/** @brief stops the work when the query is being cancelled or the backend is being terminated
 *
 * PostgreSQL services those requests with an error that long jumps out of the
 * C++ code without calling the C++ destructors, so the C++ memory is not released.
 *
 * Only a C++ exception is thrown here, the request is serviced by the caller
 * once the C++ memory has been released.
 *
 * Other pending interruptions are not a reason to stop the work.
 */
void
check_for_cancel() {
    if (INTERRUPTS_PENDING_CONDITION() && (QueryCancelPending || ProcDiePending)) {
        throw CancelException();
    }
}

struct planar_visitor {
    std::vector<II_t_rt>& m_results;
    G& m_graph;

    planar_visitor(std::vector<II_t_rt>& results, G& graph)
        : m_results(results), m_graph(graph) {}

    /*
     * The pair is also added to the graph because:
     * - boost::make_maximal_planar() needs a biconnected graph
     * - boost::make_maximal_planar() uses the adjacencies of the graph
     *   to avoid adding an edge that already exists
     */
    template <typename Vertex, typename BGraph>
    void visit_vertex_pair(Vertex u, Vertex v, BGraph& g) {
        check_for_cancel();
        boost::add_edge(u, v, g);
        m_results.push_back({m_graph[u].id, m_graph[v].id});
    }
};

/** @brief numbers the edges of the graph from 0 to num_edges - 1 */
void
index_edges(const G &graph, std::map<E, size_t> &edge_id_map) {
    edge_id_map.clear();
    size_t edge_count = 0;
    E_i ei, ei_end;
    for (boost::tie(ei, ei_end) = edges(graph.graph); ei != ei_end; ++ei) {
        edge_id_map[*ei] = edge_count++;
    }
}

/** @brief planar embedding of the graph
 *
 * @returns false when the graph is not planar
 */
bool
planar_embedding(G &graph, std::vector<vec_t> &embedding) {
    return boost::boyer_myrvold_planarity_test(
        boost::boyer_myrvold_params::graph = graph.graph,
        boost::boyer_myrvold_params::embedding = &embedding[0]);
}

std::vector<II_t_rt>
maximal_planar_edges(G &graph) {
    std::vector<II_t_rt> results;

    /* A graph with less than 3 vertices is already maximal planar */
    if (boost::num_vertices(graph.graph) < 3) return results;

    std::map<E, size_t> edge_id_map;
    boost::associative_property_map<std::map<E, size_t>>
        e_index(edge_id_map);

    std::vector<vec_t> embedding(boost::num_vertices(graph.graph));

    index_edges(graph, edge_id_map);
    check_for_cancel();
    if (!planar_embedding(graph, embedding)) {
        throw std::string("Graph is not planar");
    }

    planar_visitor vis(results, graph);

    check_for_cancel();
    boost::make_biconnected_planar(graph.graph, &embedding[0], e_index, vis);

    /* The added edges are now part of the graph: index and embed again */
    index_edges(graph, edge_id_map);
    check_for_cancel();
    if (!planar_embedding(graph, embedding)) {
        throw std::string("Graph is not planar");
    }

    check_for_cancel();
    boost::make_maximal_planar(graph.graph, &embedding[0],
        boost::get(boost::vertex_index, graph.graph), e_index, vis);

    for (auto &edge : results) {
        if (edge.d1 > edge.d2) {
            std::swap(edge.d1, edge.d2);
        }
    }
    std::sort(results.begin(), results.end(), [](const II_t_rt &a, const II_t_rt &b) {
        if (a.d1 != b.d1) return a.d1 < b.d1;
        return a.d2 < b.d2;
    });

    return results;
}

}  // namespace

namespace pgrouting {
namespace functions {

/** @brief generate the missing edges to have maximal planar graphs
 *
 * - boost::make_maximal_planar() needs a biconnected planar graph,
 *   so first the graph is made biconnected planar
 * - Disconnected graphs are handled by the boost functions directly, so no
 *   per component sub-graph is built and no edge joins two components
 * - When the query is being cancelled no edges are returned,
 *   the caller services the interruption
 */
std::vector<II_t_rt>
makeMaximalPlanar(pgrouting::UndirectedGraph &graph) {
    try {
        return maximal_planar_edges(graph);
    } catch (const CancelException&) {
        return std::vector<II_t_rt>();
    }
}

}  // namespace functions
}  // namespace pgrouting
