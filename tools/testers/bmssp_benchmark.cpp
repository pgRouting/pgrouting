// This file is part of the pgRouting project.
// Copyright (c) 2026 pgRouting developers
// SPDX-License-Identifier: GPL-2.0-or-later
//
// Standalone experiment for pgRouting issue #2945. The reference implementation
// is https://github.com/lcs147/bmssp at 0a8eb82805bad7f64dfa1b51e17656c9af4c4681.
// Build with C++20 and add the reference's single_include directory to the
// include path. For example, from the pgRouting repository root:
//   c++ -O3 -std=c++20 -isystem /path/to/bmssp/single_include \
//       tools/testers/bmssp_benchmark.cpp -o /tmp/bmssp_benchmark
//   /tmp/bmssp_benchmark 100 320
// The arguments are grid widths. Reported query times are medians over three
// sources and exclude arc loading and preprocessing, which are reported separately.

#include <algorithm>
#include <chrono>
#include <cstddef>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include <boost/graph/adjacency_list.hpp>
#include <boost/graph/dijkstra_shortest_paths.hpp>

#include "bmssp.hpp"

namespace {

using Weight = double;
using Graph = boost::adjacency_list<boost::vecS, boost::vecS, boost::directedS,
      boost::no_property, boost::property<boost::edge_weight_t, Weight>>;
using Clock = std::chrono::steady_clock;

struct Arc {
    int source;
    int target;
    Weight weight;
};

std::vector<Arc> grid_arcs(int width, std::mt19937& random) {
    std::vector<Arc> arcs;
    for (int row = 0; row < width; ++row) {
        for (int col = 0; col < width; ++col) {
            const int node = row * width + col;
            if (col + 1 < width) {
                arcs.push_back({node, node + 1, 1.0 + random() % 100});
                arcs.push_back({node + 1, node, 1.0 + random() % 100});
            }
            if (row + 1 < width) {
                arcs.push_back({node, node + width, 1.0 + random() % 100});
                arcs.push_back({node + width, node, 1.0 + random() % 100});
            }
        }
    }
    return arcs;
}

std::vector<Arc> random_arcs(int vertices, std::mt19937& random) {
    std::vector<Arc> arcs;
    for (int node = 0; node < vertices; ++node) {
        const int next = (node + 1) % vertices;
        // The cycle ensures every vertex is reachable from the same source.
        arcs.push_back({node, next, 1.0 + random() % 100});
        for (int offset = 0; offset < 2; ++offset) {
            const int target = (node + 1 + random() % (vertices - 1)) % vertices;
            arcs.push_back({node, target, 1.0 + random() % 100});
        }
    }
    return arcs;
}

template <class Call>
double time_ms(Call call) {
    const auto start = Clock::now();
    call();
    return std::chrono::duration<double, std::milli>(Clock::now() - start).count();
}

double median(std::vector<double> samples) {
    std::sort(samples.begin(), samples.end());
    return samples[samples.size() / 2];
}

void compare(const std::string& name, int vertices, const std::vector<Arc>& arcs) {
    Graph graph(vertices);
    spp::bmssp<Weight> solver(vertices);
    const double boost_build = time_ms([&] {
        for (const auto& [source, target, weight] : arcs) {
            boost::add_edge(source, target, weight, graph);
        }
    });
    const double bmssp_build = time_ms([&] {
        for (const auto& [source, target, weight] : arcs) {
            solver.addEdge(source, target, weight);
        }
        solver.prepare_graph(true);
    });

    std::vector<double> dijkstra_times;
    std::vector<double> bmssp_times;
    for (const int source : {0, vertices / 2, vertices - 1}) {
        std::vector<Weight> dijkstra_distances(vertices);
        std::vector<Weight> bmssp_distances;
        const auto distance_map = boost::make_iterator_property_map(
            dijkstra_distances.begin(), boost::get(boost::vertex_index, graph));
        dijkstra_times.push_back(time_ms([&] {
            boost::dijkstra_shortest_paths(graph, source,
                boost::distance_map(distance_map).distance_inf(solver.oo));
        }));
        bmssp_times.push_back(time_ms([&] {
            bmssp_distances = solver.execute(source).first;
        }));
        if (dijkstra_distances != bmssp_distances) {
            throw std::runtime_error(name + ": distance mismatch from source " + std::to_string(source));
        }
    }

    std::cout << name << ',' << vertices << ',' << arcs.size() << ','
              << boost_build << ',' << bmssp_build << ','
              << median(dijkstra_times) << ',' << median(bmssp_times) << '\n';
}

}  // namespace

int main(int argc, char* argv[]) {
    try {
        std::cout << std::fixed << std::setprecision(3);
        std::cout << "graph,vertices,arcs,dijkstra_build_ms,bmssp_build_ms,dijkstra_ms,bmssp_ms\n";
        const auto widths = argc == 1
            ? std::vector<std::string>{"320"}
            : std::vector<std::string>(argv + 1, argv + argc);
        for (const auto& size : widths) {
            std::size_t parsed = 0;
            const int width = std::stoi(size, &parsed);
            if (parsed != size.size() || width < 2 || width > 1500) {
                throw std::runtime_error("width must be an integer between 2 and 1500");
            }

            const int vertices = width * width;
            std::mt19937 random(2945);
            compare("grid", vertices, grid_arcs(width, random));
            compare("random", vertices, random_arcs(vertices, random));
        }
    } catch (const std::exception& error) {
        std::cerr << error.what() << '\n';
        return 1;
    }
}
