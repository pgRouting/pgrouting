/*PGR-GNU*****************************************************************
File: transitiveClosure_driver.cpp

Generated with Template by:
Copyright (c) 2015-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2019 Hang Wu
mail: nike0good@gmail.com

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

#include "drivers/transitiveClosure_driver.hpp"

#include <cstddef>
#include <cstdint>
#include <exception>
#include <sstream>
#include <string>

#include "c_types/transitiveClosure_rt.h"
#include "cpp_common/alloc.hpp"
#include "cpp_common/assert.hpp"
#include "cpp_common/base_graph.hpp"
#include "cpp_common/pgdata_getters.hpp"
#include "transitiveClosure/transitiveClosure.hpp"

namespace {

void free_result_tuples(
        TransitiveClosure_rt* &return_tuples,
        size_t &return_count) {
    using pgrouting::pgr_free;

    if (!return_tuples) {
        return_count = 0;
        return;
    }

    for (size_t i = 0; i < return_count; ++i) {
        return_tuples[i].target_array = pgr_free(return_tuples[i].target_array);
    }

    return_tuples = pgr_free(return_tuples);
    return_count = 0;
}

template <class G>
boost::adjacency_list<>
pgr_transitiveClosure(G &graph) {
    Pgr_transitiveClosure<G> fn_transitiveClosure;
    return fn_transitiveClosure.transitiveClosure(graph);
}

template <typename G>
void get_postgres_result(
        G &graph,
        TransitiveClosure_rt* &return_tuples,
        size_t &count) {
    using pgrouting::pgr_alloc;

    boost::adjacency_list<> TC = pgr_transitiveClosure(graph);
    count = boost::num_vertices(TC);
    if (count == 0) {
        return;
    }

    return_tuples = pgr_alloc(count, return_tuples);
    for (size_t idx = 0; idx < count; ++idx) {
        return_tuples[idx] = {0, 0, nullptr, 0};
    }

    size_t sequence = 0;
    boost::graph_traits<boost::adjacency_list<>>::vertex_iterator i, end;
    boost::graph_traits<boost::adjacency_list<>>::adjacency_iterator ai, a_end;
    int ii = 1;
    for (boost::tie(i, end) = boost::vertices(TC); i != end; ++i) {
        auto u = *i;
        auto uid = graph.graph[u].id;
        boost::tie(ai, a_end) = adjacent_vertices(u, TC);
        size_t adj_siz = static_cast<size_t>(a_end - ai);

        return_tuples[sequence].seq = ii++;
        return_tuples[sequence].vid = uid;

        if (adj_siz > 0) {
            return_tuples[sequence].target_array =
                pgr_alloc(adj_siz, return_tuples[sequence].target_array);
            int number = 0;
            for (; ai != a_end; ++ai) {
                auto v = *ai;
                int64_t vid = graph.graph[v].id;
                return_tuples[sequence].target_array[number++] = vid;
            }
            return_tuples[sequence].target_array_size = number;
        }

        ++sequence;
    }
}

}  // namespace

namespace pgrouting {
namespace drivers {

void do_transitiveClosure(
        const std::string &edges_sql,
        TransitiveClosure_rt* &return_tuples,
        size_t &return_count,
        std::ostringstream &log,
        std::ostringstream &notice,
        std::ostringstream &err) {
    std::string hint = edges_sql;

    try {
        pgassert(!return_tuples);
        pgassert(return_count == 0);

        auto edges = pgrouting::pgget::get_edges(edges_sql, true, false);
        if (edges.empty()) {
            notice << "No edges found";
            log << hint;
            return;
        }
        hint.clear();

        pgrouting::DirectedGraph digraph;
        digraph.insert_edges(edges);

        get_postgres_result(
                digraph,
                return_tuples,
                return_count);
    } catch (AssertFailedException &except) {
        free_result_tuples(return_tuples, return_count);
        err << except.what();
    } catch (const std::string &ex) {
        free_result_tuples(return_tuples, return_count);
        err << ex;
        log << hint;
    } catch (std::exception &except) {
        free_result_tuples(return_tuples, return_count);
        err << except.what();
    } catch (...) {
        free_result_tuples(return_tuples, return_count);
        err << "Caught unknown exception!";
    }
}

}  // namespace drivers
}  // namespace pgrouting
