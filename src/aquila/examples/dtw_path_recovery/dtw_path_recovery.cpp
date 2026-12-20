// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/functions.h"
#include "aquila/ml/Dtw.h"
#include <algorithm>
#include <cstddef>
#include <iostream>
#include <iterator>
#include <cstdlib>
#include <ctime>
#include <vector>

void draw_dtw_path(const Aquila::dtw& dtw, std::size_t xSize, std::size_t ySize)
{
    std::vector<std::vector<char>> data(ySize);
    for (auto it = data.rbegin(); it != data.rend(); ++it)
    {
        std::fill_n(std::back_inserter(*it), xSize, '.');
    }

    auto path = dtw.get_path();
    for (auto it = path.begin(); it != path.end(); ++it)
    {
        data[it->x][it->y] = 'o';
    }

    for (auto it = data.rbegin(); it != data.rend(); ++it)
    {
        std::copy(
            std::begin(*it),
            std::end(*it),
            std::ostream_iterator<char>(std::cout, " ")
        );
        std::cout << "\n";
    }
}

int main(int argc, char *argv[])
{
    std::srand(std::time(0));

    const std::size_t X_SIZE = 24, Y_SIZE = 24;
    Aquila::DtwDataType from, to;

    std::generate_n(std::back_inserter(from), Y_SIZE, [] () {
        std::vector<double> features;
        features.push_back(Aquila::random_double());
        features.push_back(Aquila::random_double());
        features.push_back(Aquila::random_double());
        return features;
    });

    std::generate_n(std::back_inserter(to), X_SIZE, [] () {
        std::vector<double> features;
        features.push_back(Aquila::random_double());
        features.push_back(Aquila::random_double());
        features.push_back(Aquila::random_double());
        return features;
    });

    Aquila::dtw dtw;
    double distance = dtw.get_distance(from, to);
    std::cout << "DTW distance (neighbors): " << distance << "\n";
    draw_dtw_path(dtw, X_SIZE, Y_SIZE);

    Aquila::dtw dtwDiag(Aquila::euclidean_distance, Aquila::dtw::Diagonals);
    distance = dtwDiag.get_distance(from, to);
    std::cout << "DTW distance (diagonals): " << distance << "\n";
    draw_dtw_path(dtwDiag, X_SIZE, Y_SIZE);

    return 0;
}
