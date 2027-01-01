/*PGR-GNU*****************************************************************
File: intarr_driver.cpp

Generated with Template by:
Copyright (c) 2015-2026 pgRouting developers
Mail: project@pgrouting.org

Design of one process & driver file by
Copyright (c) 2026 Celia Virginia Vergara Castillo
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

#include "drivers/intarr_driver.hpp"

#include <sstream>
#include <deque>
#include <vector>
#include <string>
#include <utility>
#include <cstdint>

#include "c_types/ia_rt.h"
#include "cpp_common/base_graph.hpp"
#include "cpp_common/pgdata_getters.hpp"
#include "cpp_common/utilities.hpp"
#include "cpp_common/to_postgres.hpp"

#include "transformation/transitiveClosure_solver.hpp"

namespace pgrouting {
namespace drivers {

void
do_intarr(
        const std::string &edges_sql,

        Which which,
        IA_rt* &return_tuples,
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

        using pgrouting::pgget::get_edges;
        using pgrouting::to_postgres::get_tuples;
        using pgrouting::get_name;

        using pgrouting::DirectedGraph;

        using pgrouting::functions::transitiveClosure;


        hint = edges_sql;
        auto edges = get_edges(edges_sql, true, false);

        if (edges.empty()) {
            notice << "No edges found";
            log << edges_sql;
            return;
        }

        hint = "";

        DirectedGraph digraph;

       digraph.insert_edges(edges);
       switch (which) {
                case TRANSITIVECLOSURE: {
                    auto tc = transitiveClosure(digraph);
                    return_count = get_tuples(digraph, tc, return_tuples);
                    break;
                    }
                default:
                    err << "closure_driver.cpp: Unknown function with name '" << get_name(which)
                        << "' for directed graph";
                    return;
       }

       if (return_count == 0) {
           notice << "No result found\n";
           return;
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
