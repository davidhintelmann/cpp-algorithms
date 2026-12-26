#include <gtest/gtest.h>
#include <algorithm>
#include <numeric>
#include <random>
#include <vector>

#include "algorithms/analysis.hpp"

// ---------- Helper function ----------
static std::vector<int> ascending(std::size_t n) {
    std::vector<int> arr(n);
    std::iota(arr.begin(), arr.end(), 0);
    return arr;
}

// ---------- Insertion Sort ----------
TEST(AnalysisTest, TrivialInput_IS) {
    for (std::size_t n : {0, 1}) {
        OperationCount count = count_insertion_sort(ascending(n));
        EXPECT_EQ(count.comparisons, 0u);
        EXPECT_EQ(count.moves, 0u);
    }
}

TEST(AnalysisTest, BestCaseIsLinear_IS) {
    for (std::size_t n : {2, 10, 100, 1000}) {
        OperationCount count = count_insertion_sort(ascending(n));
        EXPECT_EQ(count.comparisons, n-1);
        EXPECT_EQ(count.moves, 2*(n-1));
    }
}

TEST(AnalysisTest, WorstCaseIsQuadratic_IS) {
    for (std::size_t n : {2, 10, 100, 1000}) {
        std::vector<int> arr = ascending(n);
        std::reverse(arr.begin(), arr.end());
        OperationCount count = count_insertion_sort(arr);
        EXPECT_EQ(count.comparisons, n*(n-1)/2);
        EXPECT_EQ(count.moves, 2*(n-1) + n*(n-1)/2);
    }
}

// ---------- Merge Sort ----------
TEST(AnalysisTest, TrivialInput_MS) {
    for (std::size_t n : {0, 1}) {
        OperationCount count = count_merge_sort(ascending(n));
        EXPECT_EQ(count.comparisons, 0u);
        EXPECT_EQ(count.moves, 0u);
    }
}

TEST(AnalysisTest, AnyCaseIsLinearithmic_MS) {
    std::mt19937 rng(42);
    for (std::size_t lg_n = 1; lg_n <= 10; lg_n++) {
        const std::size_t n = std::size_t{1} << lg_n;
        std::vector<int> sorted = ascending(n);
        std::vector<int> reversed(sorted.rbegin(), sorted.rend());
        std::vector<int> shuffled = sorted;
        std::shuffle(shuffled.begin(), shuffled.end(), rng);

        for (const auto& arr : {sorted, reversed, shuffled}) {
            OperationCount count = count_merge_sort(arr);
            EXPECT_EQ(count.moves, 2*n*lg_n);
            EXPECT_GE(count.comparisons, n/2*lg_n);
            EXPECT_LE(count.comparisons, n*lg_n);
        }
    }
}
