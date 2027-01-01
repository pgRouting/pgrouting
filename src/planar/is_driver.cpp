/*PGR-GNU*****************************************************************
File: is_driver.cpp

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

#include "drivers/is_driver.hpp"

#include <sstream>
#include <vector>
#include <string>
#include <utility>
#include <cstdint>

#include "cpp_common/pgdata_getters.hpp"
#include "cpp_common/base_graph.hpp"

#include "planar/boyerMyrvold_solver.hpp"

namespace pgrouting {
namespace drivers {

bool
do_is(
        const std::string &edges_sql,
        Which which,

        std::ostringstream &log,
        std::ostringstream &notice,
        std::ostringstream &err) {
    std::string hint;

    try {
        if (edges_sql.empty()) {
            err << "Empty edges SQL";
            return 0;
        }

        using pgrouting::pgget::get_edges;
        using pgrouting::UndirectedGraph;

        using pgrouting::functions::isPlanar;

        hint = edges_sql;
        auto edges = get_edges(edges_sql, true, true);

        if (edges.empty()) {
            notice << "No edges found";
            log << edges_sql;
            return false;
        }

        UndirectedGraph undigraph;
        undigraph.insert_edges(edges);

        switch (which) {
            case ISPLANAR:
                {
                    return isPlanar(undigraph);
                    break;
                }
            default:
                break;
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
    return false;
}

}  // namespace drivers
}  // namespace pgrouting
