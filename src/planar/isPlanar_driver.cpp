/*PGR-GNU*****************************************************************
File: isPlanar_driver.cpp

Generated with Template by:
Copyright (c) 2015-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2020 Himanshu Raj
Mail: raj.himanshu2@gmail.com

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

#include "drivers/isPlanar_driver.hpp"

#include <exception>
#include <string>
#include <sstream>

#include "cpp_common/assert.hpp"
#include "cpp_common/base_graph.hpp"
#include "cpp_common/pgdata_getters.hpp"
#include "planar/boyerMyrvold.hpp"

namespace pgrouting {
namespace drivers {

bool do_isPlanar(
        const std::string &edges_sql,
        std::ostringstream &log,
        std::ostringstream & /* notice */,
        std::ostringstream &err) {
    std::string hint = edges_sql;

    try {
        auto edges = pgrouting::pgget::get_edges(
                edges_sql, true, true);

        if (edges.empty()) {
            return false;
        }

        hint.clear();

        pgrouting::UndirectedGraph undigraph;
        undigraph.insert_edges(edges);

        pgrouting::functions::Pgr_boyerMyrvold<
            pgrouting::UndirectedGraph> fn_isPlanar;

        return fn_isPlanar.isPlanar(undigraph);
    } catch (AssertFailedException &except) {
        err << except.what();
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
