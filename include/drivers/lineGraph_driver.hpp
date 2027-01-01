/*PGR-GNU*****************************************************************
File: lineGraph_driver.hpp

Copyright (c) 2026-2026 pgRouting developers
Mail: project@pgrouting.org

Function's developer:
Copyright (c) 2017 Vidhan Jain
Mail: vidhanj1307 at gmail.com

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

#ifndef INCLUDE_DRIVERS_LINEGRAPH_DRIVER_HPP_
#define INCLUDE_DRIVERS_LINEGRAPH_DRIVER_HPP_
#pragma once

#include <cstddef>
#include <string>
#include <sstream>

using Edge_rt = struct Edge_rt;

namespace pgrouting {
namespace drivers {

void do_lineGraph(
        const std::string&,
        bool,

        Edge_rt*&, size_t&,
        std::ostringstream&, std::ostringstream&, std::ostringstream&);

}  // namespace drivers
}  // namespace pgrouting

#endif  // INCLUDE_DRIVERS_LINEGRAPH_DRIVER_HPP_
