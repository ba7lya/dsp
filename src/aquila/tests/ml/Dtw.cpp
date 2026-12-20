// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/global.h"
#include "aquila/functions.h"
#include "aquila/ml/Dtw.h"
#include "UnitTest++/UnitTest++.h"
#include <vector>


void check_equal_paths(Aquila::DtwPathType expectedPath, Aquila::DtwPathType path)
{
    for (std::size_t i = 0; i < path.size(); ++i)
    {
        CHECK_EQUAL(expectedPath[i].x, path[i].x);
        CHECK_EQUAL(expectedPath[i].y, path[i].y);
    }
}


SUITE(dtw)
{
    TEST(GetPointsDimensions)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 1, 2}, arr2[SIZE] = {1, 2, 3};
        std::vector<double> v1(arr1, arr1 + SIZE), v2(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(v1);
        from.push_back(v2);
        to.push_back(v1);
        to.push_back(v2);
        to.push_back(v1);
        to.push_back(v2);

        Aquila::dtw dtw;
        dtw.get_distance(from, to);
        auto points = dtw.get_points();

        CHECK_EQUAL(from.size(), points.size());
        CHECK_EQUAL(to.size(), points[0].size());
    }

    TEST(DistanceToItself)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 1, 2}, arr2[SIZE] = {1, 2, 3};
        std::vector<double> v1(arr1, arr1 + SIZE), v2(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(v1);
        from.push_back(v2);
        to.push_back(v1);
        to.push_back(v2);

        Aquila::dtw dtw;
        double distance = dtw.get_distance(from, to);

        CHECK_CLOSE(0.0, distance, 0.000001);
    }

    TEST(ZeroDiagonalDistance)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(zeros);
        from.push_back(ones);
        from.push_back(ones);
        to.push_back(zeros);
        to.push_back(ones);
        to.push_back(ones);

        /**
         * this will give the following local Manhattan distances:
         *
         * 3 0 0
         * 3 0 0
         * 0 3 3
         *
         * and the lowest-cost path will be on the diagonal.
         */

        Aquila::dtw dtw(Aquila::manhattan_distance);
        double distance = dtw.get_distance(from, to);

        CHECK_CLOSE(0.0, distance, 0.000001);
    }

    TEST(NonZeroDiagonalDistance)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(zeros);
        from.push_back(zeros);
        from.push_back(zeros);
        to.push_back(ones);
        to.push_back(ones);
        to.push_back(ones);

        /**
         * this will give the following distances (using Manhattan for local):
         *
         * local      accumulated
         *
         * 3 3 3         3 6 9
         * 3 3 3         3 6 6
         * 3 3 3         3 3 3
         *
         * and the lowest-cost path will still be on the diagonal, but this time
         * the distance is a non-zero value.
         */

        Aquila::dtw dtw(Aquila::manhattan_distance);
        double distance = dtw.get_distance(from, to);

        CHECK_CLOSE(9.0, distance, 0.000001);
    }

    TEST(Similarity)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to1, to2;
        from.push_back(zeros);
        from.push_back(zeros);
        from.push_back(zeros);
        to1.push_back(zeros);
        to1.push_back(zeros);
        to1.push_back(ones);
        to2.push_back(zeros);
        to2.push_back(ones);
        to2.push_back(ones);

        /**
         * 000 is more "similar" to 001 than 011, therefore distance between
         * from and to1 should be smaller
         */
        Aquila::dtw dtw;
        double distance1 = dtw.get_distance(from, to1);
        double distance2 = dtw.get_distance(from, to2);

        CHECK(distance1 < distance2);
    }

    TEST(RectangularSimilarity)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to1, to2;
        from.push_back(zeros);
        from.push_back(zeros);
        from.push_back(zeros);
        to1.push_back(zeros);
        to1.push_back(ones);
        to2.push_back(ones);
        to2.push_back(ones);

        /**
         * 000 is more "similar" to 01 than 11, therefore distance between
         * from and to1 should be smaller
         */
        Aquila::dtw dtw;
        double distance1 = dtw.get_distance(from, to1);
        double distance2 = dtw.get_distance(from, to2);

        CHECK(distance1 < distance2);
    }

    TEST(TrivialPath)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(zeros);
        to.push_back(ones);

        Aquila::dtw dtw;
        dtw.get_distance(from, to);
        auto path = dtw.get_path();

        CHECK_EQUAL(1ul, path.size());

        Aquila::DtwPathType expectedPath;
        expectedPath.push_back(Aquila::dtw_point(0, 0));
        check_equal_paths(expectedPath, path);
    }

    TEST(DiagonalPath)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(zeros);
        from.push_back(zeros);
        from.push_back(zeros);
        to.push_back(ones);
        to.push_back(ones);
        to.push_back(ones);

        Aquila::dtw dtw;
        dtw.get_distance(from, to);
        auto path = dtw.get_path();

        CHECK_EQUAL(3ul, path.size());

        Aquila::DtwPathType expectedPath;
        expectedPath.push_back(Aquila::dtw_point(2, 2));
        expectedPath.push_back(Aquila::dtw_point(1, 1));
        expectedPath.push_back(Aquila::dtw_point(0, 0));
        check_equal_paths(expectedPath, path);
    }

    TEST(DiagonalPathPassTypeDiagonal)
    {
        const std::size_t SIZE = 3;
        double arr1[SIZE] = {0, 0, 0}, arr2[SIZE] = {1, 1, 1};
        std::vector<double> zeros(arr1, arr1 + SIZE), ones(arr2, arr2 + SIZE);

        Aquila::DtwDataType from, to;
        from.push_back(zeros);
        from.push_back(zeros);
        from.push_back(zeros);
        to.push_back(ones);
        to.push_back(ones);
        to.push_back(ones);

        Aquila::dtw dtw(Aquila::euclidean_distance, Aquila::dtw::Diagonals);
        dtw.get_distance(from, to);
        auto path = dtw.get_path();

        CHECK_EQUAL(2ul, path.size());

        Aquila::DtwPathType expectedPath;
        expectedPath.push_back(Aquila::dtw_point(2, 2));
        expectedPath.push_back(Aquila::dtw_point(0, 1));
        check_equal_paths(expectedPath, path);
    }
}
