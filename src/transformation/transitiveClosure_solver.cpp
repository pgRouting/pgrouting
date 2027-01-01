/*PGR-GNU*****************************************************************
File: transitiveClosure_solver.cpp

Generated with Template by:
Copyright (c) 2019-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2019 Hang Wu
mail: nike0good at gmail.com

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

#include "transformation/transitiveClosure_solver.hpp"

#include <boost/graph/transitive_closure.hpp>

#include "cpp_common/interruption.hpp"

namespace pgrouting {
namespace functions {

boost::adjacency_list <>
transitiveClosure(
        pgrouting::DirectedGraph &graph) {
    CHECK_FOR_INTERRUPTS();

    boost::adjacency_list <> tc;
    try {
        boost::transitive_closure(graph.graph, tc);
    } catch (boost::exception const& ex) {
        (void)ex;
        throw;
    } catch (std::exception &e) {
        (void)e;
        throw;
    } catch (...) {
        throw;
    }
    return tc;
}

}  // namespace functions
}  // namespace pgrouting
