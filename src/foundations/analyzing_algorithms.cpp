/*
 * Analyzing Algorithms
 * CLRS - Chapter 2.2 (insertion sort) and 2.3.2 (merge sort)
 * 
 * Instrumented copies of insertion sort and merge sort which count
 * primitive operations, so the analysis can be checked against real runs.
 *
 * Insertion sort:
 *   - Best: n-1 comparisons, 2(n-1) moves [already sorted]
 *   - Worst: n(n-1)/2 comparisons, 2(n-1) + n(n-1)/2 moves [reverse sorted]
 *
 * Merge sort (n a power of 2):
 *   - At most n lg n comparisons, exactly 2n lg n moves for any input
 */

#include <vector>
#include "algorithms/analysis.hpp"

OperationCount count_insertion_sort(std::vector<int> input) {
    OperationCount count;
    for (std::size_t i = 1; i < input.size(); i++) {
        int key = input[i];
        count.moves++;
        std::size_t j = i;
        while (j > 0) {
            count.comparisons++;
            if (input[j-1] <= key) break;
            input[j] = input[j-1];
            count.moves++;
            j--;
        }
        input[j] = key;
        count.moves++;
    }
    return count;
}

// sorts the half-open range input[begin:end)
static void merge_sort_counted(std::vector<int>& input, std::size_t begin, std::size_t end, OperationCount& count) {
    if (end - begin < 2) return;
    std::size_t mid = begin + (end-begin)/2;
    merge_sort_counted(input, begin, mid, count);
    merge_sort_counted(input, mid, end, count);

    // copy both halves out, then merge them back in
    const std::vector<int> temp(input.begin() + begin, input.begin() + end);
    count.moves += temp.size();

    const std::size_t nl = mid-begin;
    std::size_t i = 0, j = nl;
    for (std::size_t k = begin; k < end; k++) {
        bool take_left = j == temp.size();
        if (i < nl && j < temp.size()) {
            count.comparisons++;
            take_left = temp[i] <= temp[j];
        }
        input[k] = take_left ? temp[i++] : temp[j++];
        count.moves++;
    }
}

OperationCount count_merge_sort(std::vector<int> input) {
    OperationCount count;
    merge_sort_counted(input, 0, input.size(), count);
    return count;
}
