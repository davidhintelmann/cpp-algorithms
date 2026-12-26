#ifndef CPP_ALGORITHMS_ANALYSIS_HPP
#define CPP_ALGORITHMS_ANALYSIS_HPP

#include <cstddef>
#include <vector>

// Primitive operations performed on the elements being sorted
struct OperationCount {
    std::size_t comparisons = 0; // element vs. element
    std::size_t moves = 0;       // element copies, including to and from temporaries
};

// Input is taken by value, the caller's vector is left unchanged
OperationCount count_insertion_sort(std::vector<int> input);
OperationCount count_merge_sort(std::vector<int> input);

#endif
