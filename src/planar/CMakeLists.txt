# This file is part of the pgRouting project.
# Copyright (c) 2020-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE
ADD_LIBRARY(planar OBJECT
    isPlanar.c
    makeBiconnectedPlanar.c
    planarFaces.c

    is_process.cpp
    is_driver.cpp

    makeBiconnectedPlanar.cpp
    planarFaces.cpp
    boyerMyrvold_solver.cpp
)
