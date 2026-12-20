// SPDX-License-Identifier: MIT
// Copyright (c) 2026 BA7LYA

#include <gtest/gtest.h>

#include "cache.hxx"
#include "common.hxx"

namespace {

int square(int x) { return x + x; }

int increment(int x) { return x + 1; }

} // namespace

TEST(ring_buffer_storage, starts_empty) {
    ba7lya::dsp::ring_buffer_storage<int, float, 3> storage;
    EXPECT_EQ(storage.size(), 0U);
    EXPECT_EQ(storage.find(1), nullptr);
}

TEST(ring_buffer_storage, inserts_new_key) {
    ba7lya::dsp::ring_buffer_storage<int, float, 3> storage;
    EXPECT_EQ(storage.insert(1, 1.1F), 1.1F);
    EXPECT_EQ(storage.size(), 1U);
    EXPECT_NE(storage.find(1), nullptr);
    EXPECT_EQ(*storage.find(1), 1.1F);
}

TEST(ring_buffer_storage, updates_existing_key) {
    ba7lya::dsp::ring_buffer_storage<int, float, 3> storage;
    EXPECT_EQ(storage.insert(1, 1.1F), 1.1F);
    EXPECT_EQ(storage.insert(1, 2.2F), 2.2F);
    EXPECT_EQ(storage.size(), 1U);
    EXPECT_EQ(*storage.find(1), 2.2F);
}

TEST(ring_buffer_storage, keeps_distinct_keys) {
    ba7lya::dsp::ring_buffer_storage<int, float, 3> storage;
    EXPECT_EQ(storage.insert(1, 1.1F), 1.1F);
    EXPECT_EQ(storage.insert(2, 2.2F), 2.2F);
    EXPECT_EQ(storage.size(), 2U);
    EXPECT_EQ(*storage.find(1), 1.1F);
    EXPECT_EQ(*storage.find(2), 2.2F);
}

TEST(ring_buffer_storage, overflow_evicts_oldest) {
    ba7lya::dsp::ring_buffer_storage<int, float, 3> storage;
    storage.insert(1, {});
    storage.insert(2, {});
    storage.insert(3, {});
    storage.insert(4, {});
    EXPECT_EQ(storage.size(), 3U);
    EXPECT_EQ(storage.find(1), nullptr);
    EXPECT_NE(storage.find(2), nullptr);
    EXPECT_NE(storage.find(3), nullptr);
    EXPECT_NE(storage.find(4), nullptr);
}

TEST(cache, caches_repeated_function_calls) {
    const auto cache = ba7lya::dsp::make_cache();
    EXPECT_EQ(square(2), 4);
    EXPECT_EQ(ba7lya::dsp::cached(cache.get(), square, 2), 4);
    EXPECT_EQ(ba7lya::dsp::cached(cache.get(), square, 2), 4);
}

TEST(cache, distinguishes_functions_with_same_return_type) {
    const auto cache = ba7lya::dsp::make_cache();
    EXPECT_EQ(ba7lya::dsp::cached(cache.get(), square, 2), 4);
    EXPECT_EQ(ba7lya::dsp::cached(cache.get(), increment, 2), 3);
}
