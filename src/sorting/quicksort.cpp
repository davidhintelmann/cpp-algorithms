/*
 * Quicksort
 * CLRS - Chapter 7.1
 * 
 * Time Complexity:
 *   - Best: O(n log n)
 *   - Worst: O(n^2) [already sorted, or all elements equal]
 *   - Average: O(n log n)
 *
 * Space Complexity: O(log n) [recursion stack]
 */

#include <vector>
#include <algorithm>
#include "algorithms/sorting.hpp"

// partition input[p:r] around the pivot input[r], returns the pivot's final index
static std::size_t partition(std::vector<int>& input, std::size_t p, std::size_t r) {
    int pivot = input[r];
    std::size_t i = p; // input[p:i-1] holds the elements <= pivot
    for (std::size_t j = p; j < r; j++) {
        if (input[j] <= pivot) {
            std::swap(input[i], input[j]);
            i++;
        }
    }
    std::swap(input[i], input[r]);
    return i;
}

void quicksort(std::vector<int>& input, std::size_t p, std::size_t r) {
    if (input.empty()) return;
    // recurse into the smaller side and loop on the larger one,
    // this keeps the stack depth O(log n) even in the worst case
    while (p < r) {
        std::size_t q = partition(input, p, r);
        if (q-p < r-q) {
            if (q > p) quicksort(input, p, q-1); // guard q-1 from wrapping when q is 0
            p = q+1;
        } else {
            quicksort(input, q+1, r);
            r = q-1; // q > p here, so this can not wrap
        }
    }
}
