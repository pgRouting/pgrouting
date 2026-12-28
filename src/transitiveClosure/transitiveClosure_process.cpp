/*PGR-GNU*****************************************************************
File: transitiveClosure_process.cpp

Copyright (c) 2026 pgRouting developers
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

#include "process/transitiveClosure_process.h"

#include <cstddef>
#include <sstream>

extern "C" {
#include "c_common/postgres_connection.h"
#include "c_common/e_report.h"
#include "c_common/time_msg.h"
}

#include "c_types/transitiveClosure_rt.h"
#include "cpp_common/alloc.hpp"
#include "drivers/transitiveClosure_driver.hpp"

namespace {

void free_result_tuples(
        TransitiveClosure_rt **result_tuples,
        size_t *result_count) {
    using pgrouting::pgr_free;

    if (!(*result_tuples)) {
        *result_count = 0;
        return;
    }

    for (size_t i = 0; i < *result_count; ++i) {
        (*result_tuples)[i].target_array =
            pgr_free((*result_tuples)[i].target_array);
    }

    *result_tuples = pgr_free(*result_tuples);
    *result_count = 0;
}

}  // namespace

void pgr_process_transitiveClosure(
        const char* edges_sql,
        TransitiveClosure_rt **result_tuples,
        size_t *result_count) {
    if (!result_tuples || !result_count) {
        return;
    }

    pgr_SPI_connect();

    char *log_msg = nullptr;
    char *notice_msg = nullptr;
    char *err_msg = nullptr;

    {
        std::ostringstream log;
        std::ostringstream notice;
        std::ostringstream err;

        clock_t start_t = clock();

        pgrouting::drivers::do_transitiveClosure(
                edges_sql ? edges_sql : "",
                *result_tuples,
                *result_count,
                log, notice, err);

        time_msg("processing pgr_transitiveClosure()", start_t, clock());

        if (!err.str().empty()) {
            free_result_tuples(result_tuples, result_count);
        }

        log_msg = pgrouting::to_pg_msg(log);
        notice_msg = pgrouting::to_pg_msg(notice);
        err_msg = pgrouting::to_pg_msg(err);
    }

    /* All C++ streams are destroyed before pgr_global_report can longjmp. */
    pgr_global_report(&log_msg, &notice_msg, &err_msg);
    pgr_SPI_finish();
}
