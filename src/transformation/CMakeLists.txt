# This file is part of the pgRouting project.
# Copyright (c) 2019-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE

ADD_LIBRARY(transformation OBJECT
    transitiveClosure.c

    intarr_driver.cpp
    closure_process.cpp

    transitiveClosure_solver.cpp
)
