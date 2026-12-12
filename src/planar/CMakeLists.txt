# This file is part of the pgRouting project.
# Copyright (c) 2020-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE
ADD_LIBRARY(planar OBJECT
    isPlanar.c
    isPlanar_driver.cpp

    makeBiconnectedPlanar.c
    makeBiconnectedPlanar.cpp
    makeMaximalPlanar.c
    makeMaximalPlanar.cpp
    planarFaces.c

    planarFaces.cpp
)
