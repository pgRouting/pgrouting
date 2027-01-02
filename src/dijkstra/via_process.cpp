/*PGR-GNU*****************************************************************
File: shortestPath_process.cpp

Copyright (c) 2025-2026 pgRouting developers
Mail: project@pgrouting.org

Design of one process & driver file by
Copyright (c) 2025 Celia Virginia Vergara Castillo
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

#include "process/via_process.h"

extern "C" {
#include "c_common/postgres_connection.h"
#include "c_common/e_report.h"
#include "c_common/time_msg.h"
}

#include <string>
#include <sstream>

#include "c_types/routes_t.h"

#include "cpp_common/report_messages.hpp"
#include "cpp_common/utilities.hpp"
#include "cpp_common/assert.hpp"
#include "cpp_common/alloc.hpp"

#include "drivers/via_driver.hpp"
#include "drivers/viaWithPoints_driver.hpp"


void pgr_process_via(
        const char *edges_sql,
        const char *restrictions_sql,
        const char *points_sql,
        ArrayType* viaArr,

        bool directed,
        bool strict,
        bool U_turn_on_edge,

        char driving_side,
        bool details,

        enum Which which,
        Routes_t** return_tuples, size_t* return_count) {
    pgassert(edges_sql);
    pgassert(!(*return_tuples));
    pgassert(*return_count == 0);
    pgr_SPI_connect();

    std::ostringstream log;
    std::ostringstream err;
    std::ostringstream notice;

    clock_t start_t = clock();
    switch (which) {
        case DIJKSTRAVIA:
        case TRSPVIA:
            pgrouting::drivers::do_via(
                    edges_sql? edges_sql : "",
                    restrictions_sql? restrictions_sql : "",
                    viaArr,

                    directed,
                    strict,
                    U_turn_on_edge,

                    which,

                    (*return_tuples), (*return_count),
                    log, notice, err);
            break;
        case DIJKSTRAVIAWP:
        case TRSPVIAWP:
            pgrouting::drivers::do_viaWithPoints(
                    edges_sql? edges_sql : "",
                    restrictions_sql? restrictions_sql : "",
                    points_sql? points_sql : "",
                    viaArr,

                    directed,
                    strict,
                    U_turn_on_edge,
                    driving_side,
                    details,

                    which,

                    (*return_tuples), (*return_count),
                    log, notice, err);
            break;
        default:
            err << "Unknown via function";
    }


    auto name = std::string(" processing ") + pgrouting::get_name(which);
    time_msg(name.c_str(), start_t, clock());

    if (!err.str().empty() && (*return_tuples)) {
        pfree(*return_tuples);
        (*return_tuples) = nullptr;
        (*return_count) = 0;
    }

    pgrouting::report_messages(log, notice, err);
    pgr_SPI_finish();
}
