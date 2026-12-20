// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include "aquila/Exceptions.h"
#include "UnitTest++/UnitTest++.h"


SUITE(Exceptions)
{
    TEST(exception)
    {
        try
        {
            throw Aquila::exception("message");
        }
        catch (const Aquila::exception& exc)
        {
            CHECK_EQUAL("message", exc.what());
        }
    }

    TEST(format_exception)
    {
        try
        {
            throw Aquila::format_exception("message");
        }
        catch (const Aquila::format_exception& exc)
        {
            CHECK_EQUAL("message", exc.what());
        }
    }

    TEST(configuration_exception)
    {
        try
        {
            throw Aquila::configuration_exception("message");
        }
        catch (const Aquila::configuration_exception& exc)
        {
            CHECK_EQUAL("message", exc.what());
        }
    }
}
