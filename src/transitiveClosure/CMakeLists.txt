# This file is part of the pgRouting project.
# Copyright (c) 2019-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE
ADD_LIBRARY(transitiveClosure OBJECT
    transitiveClosure.c
    transitiveClosure_process.cpp
    transitiveClosure_driver.cpp
    )
