// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <iostream>
#include <iomanip>
#include <string>
#include "UnitTest++/TestDetails.h"
#include "UnitTest++/TestReporterStdout.h"
#include "UnitTest++/TestRunner.h"
#include "UnitTest++/Test.h"


class aquila_test_reporter : public UnitTest::TestReporterStdout
{
    void report_test_start(UnitTest::TestDetails const& test)
    {
        std::cout << std::setw(64) << std::setfill('.') << std::left;
        std::cout << test.suiteName + std::string("::") + test.testName;
    }

    void report_test_finish(UnitTest::TestDetails const& /* test */, float secondsElapsed)
    {
        std::cout << " [";
        if (secondsElapsed < 0.05) {
            std::cout << "\033[92m";
        } else if (secondsElapsed < 0.5) {
            std::cout << "\033[93m";
        } else {
            std::cout << "\033[1m\033[91m";
        }
        std::cout << secondsElapsed * 1000 << "\033[0m ms]" << std::endl;
    }
};


int main()
{
    aquila_test_reporter reporter;
    UnitTest::TestRunner runner(reporter);
    return runner.RunTestsIf(UnitTest::Test::GetTestList(), NULL, UnitTest::True(), 0);
}
