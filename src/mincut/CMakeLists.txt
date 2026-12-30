# This file is part of the pgRouting project.
# Copyright (c) 2018-2026 pgRouting developers
# License: GPL-2 See https://github.com/pgRouting/pgrouting/blob/main/LICENSE
ADD_LIBRARY(mincut OBJECT
    stoerWagner.c
    stoerWagner_process.cpp
    stoerWagner_driver.cpp
    )
