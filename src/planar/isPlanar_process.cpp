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
}

#include <sstream>

#include "cpp_common/report_messages.hpp"
#include "drivers/isPlanar_driver.hpp"

bool pgr_process_isPlanar(const char* edges_sql) {
    pgr_SPI_connect();

    std::ostringstream log;
    std::ostringstream notice;
    std::ostringstream err;

    clock_t start_t = clock();

    const bool result = pgrouting::drivers::do_isPlanar(
            edges_sql ? edges_sql : "",
            log, notice, err);

    time_msg(" processing pgr_isPlanar", start_t, clock());

    pgrouting::report_messages(log, notice, err);
    pgr_SPI_finish();

    return result;
}
