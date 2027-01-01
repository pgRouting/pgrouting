/*PGR-GNU*****************************************************************
File: boyerMyrvold_solver.hpp

Generated with Template by:
Copyright (c) 2007-2026 pgRouting developers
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

#ifndef INCLUDE_PLANAR_BOYERMYRVOLD_SOLVER_HPP_
#define INCLUDE_PLANAR_BOYERMYRVOLD_SOLVER_HPP_
#pragma once

#include <cstddef>
#include <map>
#include <vector>

#include "cpp_common/base_graph.hpp"

namespace pgrouting {
namespace functions {

/** @brief The is planar function */
bool isPlanar(const pgrouting::UndirectedGraph &graph);

}  // namespace functions
}  // namespace pgrouting

#endif  // INCLUDE_PLANAR_BOYERMYRVOLD_SOLVER_HPP_
