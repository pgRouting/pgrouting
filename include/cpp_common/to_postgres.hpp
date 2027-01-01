/*PGR-GNU*****************************************************************
File: to_postgres.hpp

Copyright (c) 2025-2026 pgRouting developers
Mail: project@pgrouting.org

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

#ifndef INCLUDE_CPP_COMMON_TO_POSTGRES_HPP_
#define INCLUDE_CPP_COMMON_TO_POSTGRES_HPP_
#pragma once

#include <vector>
#include <deque>
#include <map>
#include <cstddef>

#include "c_common/enums.h"
#include "c_types/contractionHierarchies_rt.h"
#include "c_types/ia_rt.h"
#include "c_types/iid_t_rt.h"
#include "c_types/ii_t_rt.h"
#include "c_types/routes_t.h"
#include "c_types/path_rt.h"
#include "c_types/mst_rt.h"
#include "c_types/flow_t.h"

#include "cpp_common/path.hpp"
#include "cpp_common/base_graph.hpp"
#include "cpp_common/alloc.hpp"
#include "cpp_common/circuits_t.hpp"
#include "cpp_common/identifiers.hpp"


namespace pgrouting {
namespace to_postgres {
namespace detail {

/** @brief Count results that are going to be passed to postgres */
size_t count_rows(const std::vector<std::vector<double>>&);

}  // namespace detail

/**
 * @brief Via Routes save on a C array
 */
size_t get_viaRoute(std::deque<pgrouting::Path>&, Routes_t**);

/**
 * @brief get tuples from a Path to a Path_rt
 */
size_t get_tuples(const std::deque<pgrouting::Path>&, Path_rt*&);

/**
 * @brief get tuples from a Path to a MST_rt
 */
size_t get_tuples(const std::deque<pgrouting::Path>&, MST_rt*&);

/**
 * @brief get tuples for Flow_t
 */
size_t get_tuples(const std::vector<Flow_t>&, Flow_t*&);

/**
 * @brief get tuples for Path_rt
 */
size_t
get_tuples(std::vector<Path_rt>&, const std::vector<Edge_t>&, Path_rt*&);

/**
 * @brief get tuples from a set of arc-distinct circuits to a Path_rt
 */
size_t
get_tuples(
        const pgrouting::types::Circuits&,
        Path_rt*&,
        Which);

size_t
get_tuples(const std::vector<II_t_rt>&, II_t_rt*&);

size_t
get_tuples(std::vector<std::vector<int64_t>>&, II_t_rt*&);

/**
 * @brief get tuples for IID_t_rt
 */
size_t
get_tuples(const std::vector<IID_t_rt>&, IID_t_rt*&);

/**
 * @brief get tuples for spanning tree driver
 */
size_t get_tuples(
        const std::vector<MST_rt>&,
        const std::deque<pgrouting::Path>&,
        const std::vector<std::map<int64_t, int64_t>>&,
        MST_rt*&);

/**
 * @brief get tuples from a vector of MST_rt to a MST_rt
 */
size_t get_tuples(const std::vector<MST_rt>&, MST_rt*&);

/**
 * @brief get tuples from Identifiers
 */
template <class T>
size_t get_identifiers(
        const Identifiers<T> &ids,
        int64_t* &tuples) {
    pgassert(!tuples);

    auto count = ids.size();
    if (count == 0) return 0;

    tuples = pgrouting::pgr_alloc(count, tuples);

    size_t i = 0;
    for (const auto &id : ids) {
        tuples[i++] = id;
    }
    return count;
}

/** @brief Vector of vertices id are saved on a C array
 *
 * @param[in] graph Created graph with the base Graph
 * @param[in] data data[i] -> the ith element of the vector contains the vertex id
 * @param[out] count The size of the vector
 * @param[out] tuples The C array of bigint
 *
 * bigint results[i]
 */
template <class G>
void get_vertexId(
            const G &graph,
            const std::vector<typename G::V> &data,
            size_t &count,
            int64_t* &tuples) {
    count = data.size();
    tuples = pgrouting::pgr_alloc(count, tuples);

    size_t seq = 0;
    for (auto const &v : data) {
        tuples[seq] = graph.graph[v].id;
        ++seq;
    }
}

/** @brief Stored results on a vector are saved on a C array
 *
 * @param[in] graph Created graph with the base Graph
 * @param[in] results results[i] -> the ith element of the vector contains the results
 * @param[out] tupcount The size of the vector
 * @param[out] tuples The C array of <bigint, bigint, float>
 *
 * <bigint, bigint, float> =  < i , 0, results[i] >
 *
 * Currently works for pgr_betweennessCentrality
 */
template <class G>
void vector_to_tuple(
            const G &graph,
            const std::vector<double> results,
            size_t &tupcount,
            IID_t_rt *&tuples) {
    tupcount = results.size();
    tuples = pgrouting::pgr_alloc(tupcount, (tuples));

    size_t seq = 0;
    constexpr double kDirectedCostFactor{2.0};
    for (typename G::V v_i = 0; v_i < graph.num_vertices(); ++v_i) {
        (tuples)[seq].from_vid = graph[v_i].id;
        /*
         * These 2 lines are specifically for pgr_betweennessCentrality
         */
        (tuples)[seq].to_vid = 0;
        (tuples)[seq].cost = graph.is_directed()? results[v_i] / kDirectedCostFactor : results[v_i];
        seq++;
    }
}

/** @brief Stored results on a vector are saved on a C array
 *
 * @param[in] graph Created graph with the base Graph
 * @param[in] matrix matrix[i,j] -> the i,j element contains the results
 * @param[out] tupcount the size of the C array
 * @param[out] tuples The C array of <bigint, bigint, float>
 *
 * <bigint, bigint, float> =  <i , j, results[i,j]>
 *
 * Currently works for
 * - pgr_johnson
 * - pgr_floydWarshall
 */
template <class G>
void matrix_to_tuple(
        const G &graph,
        const std::vector<std::vector<double>> &matrix,
        size_t &tupcount,
        IID_t_rt* &tuples) {
    tupcount = detail::count_rows(matrix);
    tuples = pgr_alloc(tupcount, tuples);

    size_t seq = 0;
    for (typename G::V v_i = 0; v_i < graph.num_vertices(); v_i++) {
        for (typename G::V v_j = 0; v_j < graph.num_vertices(); v_j++) {
            if (v_i == v_j) continue;
            if (matrix[v_i][v_j] != (std::numeric_limits<double>::max)()) {
                tuples[seq].from_vid = graph[v_i].id;
                tuples[seq].to_vid = graph[v_j].id;
                tuples[seq].cost =  matrix[v_i][v_j];
                seq++;
            }
        }
    }
}

/** @brief get tuples from a transitive closure graph to an IA_rt
 *
 * @param[in] graph Created graph with the base Graph
 * @param[in] tc Transitive closure of graph
 * @param[out] tuples The C array of <vertex id, adjacent vertex ids, size>
 */
template <class G>
size_t
get_tuples(
        const G &graph,
        const boost::adjacency_list<> &tc,
        IA_rt *&tuples) {
    size_t count = boost::num_vertices(tc);
    tuples = pgr_alloc(count, tuples);

    size_t sequence = 0;
    boost::graph_traits<boost::adjacency_list<>>::vertex_iterator i, end;
    boost::graph_traits<boost::adjacency_list<>>::adjacency_iterator ai, a_end;
    for (boost::tie(i, end) = boost::vertices(tc); i != end; ++i) {
        auto u = *i;
        int64_t *target_array = nullptr;
        auto uid = graph.graph[u].id;
        boost::tie(ai, a_end) = adjacent_vertices(u, tc);
        size_t adj_siz = static_cast<size_t>(a_end - ai);
        target_array = pgr_alloc(adj_siz, target_array);
        int number = 0;
        for (; ai != a_end; ++ai) {
            auto v = *ai;
            target_array[number++] = graph.graph[v].id;
        }
        tuples[sequence] = {uid, target_array, number};
        ++sequence;
    }
    return count;
}

/** @brief returns results to the SQL function
    @param [in] graph created graph
    @param [out] return_tuples tuples containing the results to pass to the SQL function
    @param [out] count string stream containing log information

  Currently works for pgr_contractionHierarchies
*/
template <class G>
void graph_to_tuple(
        G &graph,
        contractionHierarchies_rt **return_tuples,
        size_t *count) {
    using pgrouting::pgr_alloc;
    auto modified_vertices(graph.get_modified_vertices());
    auto shortcut_edges(graph.get_shortcuts());

    (*count) = modified_vertices.size() + shortcut_edges.size();
    (*return_tuples) = pgr_alloc((*count), (*return_tuples));
    size_t sequence = 0;

    for (const auto id : modified_vertices) {
        auto v = graph.get_V(id);
        int64_t* contracted_vertices = NULL;
        auto vids = graph[v].contracted_vertices();
        int64_t o = graph.get_vertex_order(id);
        int64_t m = graph.get_vertex_metric(id);

        contracted_vertices = pgr_alloc(vids.size(), contracted_vertices);

        int count = 0;
        for (const auto id : vids) {
            contracted_vertices[count++] = id;
        }
        (*return_tuples)[sequence] = {
            id,
            const_cast<char*>("v"),
            -1, -1, -1.00,
            contracted_vertices,
            count,
            o, m};

        ++sequence;
    }

    int64_t eid = 0;
    for (auto e : shortcut_edges) {
        auto edge = graph[e];
        int64_t* contracted_vertices = NULL;
        const auto vids(edge.contracted_vertices());
        pgassert(!vids.empty());

        contracted_vertices = pgr_alloc(vids.size(), contracted_vertices);
        int count = 0;
        for (const auto vid : vids) {
            contracted_vertices[count++] = vid;
        }
        (*return_tuples)[sequence] = {
            --eid,
            const_cast<char*>("e"),
            edge.source, edge.target, edge.cost,
            contracted_vertices, count, -1, -1};
        ++sequence;
    }
}

}  // namespace to_postgres
}  // namespace pgrouting

#endif  // INCLUDE_CPP_COMMON_TO_POSTGRES_HPP_
