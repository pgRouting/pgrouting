/*PGR-GNU*****************************************************************
File: isPlanar_process.cpp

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

#include "process/isPlanar_process.h"

extern "C" {
#include "c_common/postgres_connection.h"
#include "c_common/time_msg.h"
#include "c_common/e_report.h"
}

#include <sstream>

#include "cpp_common/alloc.hpp"
#include "drivers/isPlanar_driver.hpp"

bool pgr_process_isPlanar(const char* edges_sql) {
    pgr_SPI_connect();

    bool result = false;
    char *log_msg = nullptr;
    char *notice_msg = nullptr;
    char *err_msg = nullptr;

    {
        std::ostringstream log;
        std::ostringstream notice;
        std::ostringstream err;

        clock_t start_t = clock();

        result = pgrouting::drivers::do_isPlanar(
                edges_sql ? edges_sql : "",
                log, notice, err);

        time_msg(" processing pgr_isPlanar", start_t, clock());

        log_msg = pgrouting::to_pg_msg(log);
        notice_msg = pgrouting::to_pg_msg(notice);
        err_msg = pgrouting::to_pg_msg(err);
    }

    pgr_global_report(&log_msg, &notice_msg, &err_msg);
    pgr_SPI_finish();

    return result;
}
