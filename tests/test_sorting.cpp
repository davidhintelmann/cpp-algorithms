#include <gtest/gtest.h>
#include <vector>
#include <array>
#include <list>
#include <deque>
#include <string>
#include <set>
#include <map>
// #include <span> // C++20
#include <algorithm>
#include <functional>
#include <limits>
#include <random>

// Include your sorting headers
#include "algorithms/sorting.hpp"  // adjust path if needed

// ---------- Helper function ----------
template <typename SortFunc>
void run_sort_test(SortFunc sort_function) {
    std::vector<int> input    = {5, 2, 9, 1, 5, 6};
    std::vector<int> expected = {1, 2, 5, 5, 6, 9};

    sort_function(input);

    EXPECT_EQ(input, expected);
}

// ---------- Tests Input/Output ----------
// Bubble Sort
TEST(SortingTest, BubbleSort) {run_sort_test([](std::vector<int>& arr) {bubble_sort(arr);});}

TEST(SortingTest, EmptyVector_BS) {
    std::vector<int> arr;
    bubble_sort(arr);
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_BS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    bubble_sort(arr);
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_BS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    bubble_sort(arr);
    EXPECT_EQ(arr, expect);
}
// Insertion Sort
TEST(SortingTest, InsertionSort) {run_sort_test([](std::vector<int>& arr) {insertion_sort(arr);});}

TEST(SortingTest, EmptyVector_IS) {
    std::vector<int> arr;
    insertion_sort(arr);
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_IS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    insertion_sort(arr);
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_IS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    insertion_sort(arr);
    EXPECT_EQ(arr, expect);
}

// Merge Sort
TEST(SortingTest, MergeSort) {run_sort_test([](std::vector<int>& arr) {merge_sort(arr, 0, arr.size()-1);});}

TEST(SortingTest, EmptyVector_MS) {
    std::vector<int> arr;
    merge_sort(arr, 0, arr.size()-1);
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_MS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    merge_sort(arr, 0, arr.size()-1);
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_MS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    merge_sort(arr, 0, arr.size()-1);
    EXPECT_EQ(arr, expect);
}

// Modern insertion sort
TEST(SortingTest, ModernInsertionSort) {run_sort_test([](std::vector<int>& arr) {insertion_sort_template(arr.begin(), arr.end());});}

TEST(SortingTest, EmptyVector_MIS) {
    std::vector<int> arr;
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_MIS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_MIS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, expect);
}

TEST(SortingTest, ReverseSorted_MIS_array) {
    std::array<int, 5> arr    = {5, 4, 3, 2, 1};
    std::array<int, 5> expect = {1, 2, 3, 4, 5};
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, expect);
}

TEST(SortingTest, ReverseSorted_MIS_list) {
    std::list<int> arr    = {5, 4, 3, 2, 1};
    std::list<int> expect = {1, 2, 3, 4, 5};
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, expect);
}

TEST(SortingTest, ReverseSorted_MIS_deque) {
    std::deque<int> arr    = {5, 4, 3, 2, 1};
    std::deque<int> expect = {1, 2, 3, 4, 5};
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, expect);
}

TEST(SortingTest, ReverseSorted_MIS_string) {
    std::string arr    = "edcba";
    std::string expect = "abcde";
    insertion_sort_template(arr.begin(), arr.end());
    EXPECT_EQ(arr, expect);
}

// need to use C++20
// TEST(SortingTest, ReverseSorted_MIS_span) {
//     int raw[] = {5, 4, 3, 2, 1};
//     std::span<int> arr(raw);
//     int expected_raw[] = {1, 2, 3, 4, 5};
//     std::span<int> expect(expected_raw);
//     insertion_sort_template(arr.begin(), arr.end());
//     EXPECT_TRUE(std::equal(arr.begin(), arr.end(), expect.begin()));
// }

// Heapsort
TEST(SortingTest, Heapsort) {run_sort_test([](std::vector<int>& arr) {heapsort(arr);});}

TEST(SortingTest, EmptyVector_HS) {
    std::vector<int> arr;
    heapsort(arr);
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_HS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    heapsort(arr);
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_HS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    heapsort(arr);
    EXPECT_EQ(arr, expect);
}

// Quicksort
TEST(SortingTest, Quicksort) {run_sort_test([](std::vector<int>& arr) {quicksort(arr, 0, arr.size()-1);});}

TEST(SortingTest, EmptyVector_QS) {
    std::vector<int> arr;
    quicksort(arr, 0, arr.size()-1);
    EXPECT_TRUE(arr.empty());
}

TEST(SortingTest, AlreadySorted_QS) {
    std::vector<int> arr    = {1, 2, 3, 4, 5};
    std::vector<int> before = arr;
    quicksort(arr, 0, arr.size()-1);
    EXPECT_EQ(arr, before);
}

TEST(SortingTest, ReverseSorted_QS) {
    std::vector<int> arr    = {5, 4, 3, 2, 1};
    std::vector<int> expect = {1, 2, 3, 4, 5};
    quicksort(arr, 0, arr.size()-1);
    EXPECT_EQ(arr, expect);
}

// Merge sort and quicksort take an inclusive range, elements outside of it must not move
TEST(SortingTest, SubRange_MS) {
    std::vector<int> arr    = {9, 5, 3, 4, 0};
    std::vector<int> expect = {9, 3, 4, 5, 0};
    merge_sort(arr, 1, 3);
    EXPECT_EQ(arr, expect);
}

TEST(SortingTest, SubRange_QS) {
    std::vector<int> arr    = {9, 5, 3, 4, 0};
    std::vector<int> expect = {9, 3, 4, 5, 0};
    quicksort(arr, 1, 3);
    EXPECT_EQ(arr, expect);
}

// Equal keys must keep their relative order
TEST(SortingTest, Stable_MIS) {
    struct Item {
        int key;
        char label;
        bool operator>(const Item& other) const { return key > other.key; }
    };
    std::vector<Item> arr = {{2, 'a'}, {1, 'b'}, {2, 'c'}, {1, 'd'}};
    insertion_sort_template(arr.begin(), arr.end());

    std::string labels;
    for (const Item& item : arr) labels += item.label;
    EXPECT_EQ(labels, "bdac");
}

// ---------- Edge cases shared by every algorithm ----------
struct SortCase {
    const char* name;
    std::function<void(std::vector<int>&)> sort;
};

class AllSortsTest : public ::testing::TestWithParam<SortCase> {
protected:
    // std::sort is the reference
    void check(std::vector<int> arr) {
        std::vector<int> expect = arr;
        std::sort(expect.begin(), expect.end());
        GetParam().sort(arr);
        EXPECT_EQ(arr, expect);
    }
};

TEST_P(AllSortsTest, SingleElement) { check({7}); }
TEST_P(AllSortsTest, TwoElements)   { check({2, 1}); }
TEST_P(AllSortsTest, AllEqual)      { check(std::vector<int>(100, 3)); }

TEST_P(AllSortsTest, NegativesAndLimits) {
    check({0, -1, std::numeric_limits<int>::max(), 5, std::numeric_limits<int>::min(), -1});
}

TEST_P(AllSortsTest, RandomInputs) {
    std::mt19937 rng(42); // fixed seed, failures are reproducible
    std::uniform_int_distribution<int> value(-50, 50); // narrow range forces duplicates
    for (std::size_t n = 0; n <= 200; n++) {
        std::vector<int> arr(n);
        for (int& x : arr) x = value(rng);
        check(arr);
    }
}

INSTANTIATE_TEST_SUITE_P(Sorting, AllSortsTest, ::testing::Values(
    SortCase{"BubbleSort",            [](std::vector<int>& arr) {bubble_sort(arr);}},
    SortCase{"InsertionSort",         [](std::vector<int>& arr) {insertion_sort(arr);}},
    SortCase{"InsertionSortTemplate", [](std::vector<int>& arr) {insertion_sort_template(arr.begin(), arr.end());}},
    SortCase{"MergeSort",             [](std::vector<int>& arr) {merge_sort(arr, 0, arr.size()-1);}},
    SortCase{"Heapsort",              [](std::vector<int>& arr) {heapsort(arr);}},
    SortCase{"Quicksort",             [](std::vector<int>& arr) {quicksort(arr, 0, arr.size()-1);}}
), [](const auto& info) {return std::string(info.param.name);});
