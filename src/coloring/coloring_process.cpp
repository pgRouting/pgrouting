/*PGR-GNU*****************************************************************
File: coloring_process.cpp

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

#include "process/coloring_process.h"

extern "C" {
#include "c_common/postgres_connection.h"
#include "c_common/e_report.h"
#include "c_common/time_msg.h"
}

#include <string>
#include <sstream>

#include "c_types/ii_t_rt.h"

#include "cpp_common/report_messages.hpp"
#include "cpp_common/utilities.hpp"
#include "cpp_common/assert.hpp"
#include "cpp_common/alloc.hpp"

#include "drivers/coloring_driver.hpp"

static void run_coloring_process(
        const char* edges_sql,
        bool directed,
        int64_t root_vertex,
        enum Which which,
        II_t_rt **result_tuples,
        size_t *result_count) {
    pgassert(!(*result_tuples));
    pgassert(*result_count == 0);
    pgr_SPI_connect();

    std::ostringstream log;
    std::ostringstream err;
    std::ostringstream notice;

    clock_t start_t = clock();
    pgrouting::drivers::do_coloring(
            edges_sql? edges_sql : "",
            directed,
            which,
            (*result_tuples), (*result_count),
            log, notice, err,
            root_vertex);

    auto name = std::string(" processing ") + pgrouting::get_name(which);
    time_msg(name.c_str(), start_t, clock());

    if (!err.str().empty() && (*result_tuples)) {
        pfree(*result_tuples);
        (*result_tuples) = nullptr;
        (*result_count) = 0;
    }

    pgrouting::report_messages(log, notice, err);
    pgr_SPI_finish();
}

void pgr_process_coloring(
        const char* edges_sql,
        bool directed,

        enum Which which,
        II_t_rt **result_tuples,
        size_t *result_count) {
    run_coloring_process(edges_sql, directed, 0, which, result_tuples, result_count);
}

void pgr_process_coloring_root(
        const char* edges_sql,
        int64_t root_vertex,
        enum Which which,
        II_t_rt **result_tuples,
        size_t *result_count) {
    run_coloring_process(edges_sql, true, root_vertex, which, result_tuples, result_count);
}
