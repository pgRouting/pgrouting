# This file is part of the pgRouting project.
# Copyright (c) 2017-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE
ADD_LIBRARY(lineGraph OBJECT
    lineGraphFull.c
    lineGraphFull_process.cpp
    lineGraphFull_driver.cpp
    lineGraph.c
    lineGraph_driver.cpp
    )
