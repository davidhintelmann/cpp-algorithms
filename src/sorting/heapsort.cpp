/*
 * Heapsort
 * CLRS - Chapter 6.4
 * 
 * Time Complexity:
 *   - Best: O(n log n) [distinct elements]
 *   - Worst: O(n log n)
 *   - Average: O(n log n)
 *
 * Space Complexity: O(1)
 */

#include <vector>
#include <algorithm>
#include "algorithms/sorting.hpp"

// float input[i] down until the subtree rooted at i is a max-heap,
// assumes both child subtrees already are. Only input[0:heap_size-1] is in the heap
static void max_heapify(std::vector<int>& input, std::size_t i, std::size_t heap_size) {
    while (true) {
        std::size_t left = 2*i+1;
        std::size_t right = left+1;
        std::size_t largest = i;

        if (left < heap_size && input[left] > input[largest]) largest = left;
        if (right < heap_size && input[right] > input[largest]) largest = right;
        if (largest == i) return;

        std::swap(input[i], input[largest]);
        i = largest;
    }
}

static void build_max_heap(std::vector<int>& input) {
    // elements from size/2 onwards are leaves, which are already max-heaps
    for (std::size_t i = input.size()/2; i > 0; i--) {
        max_heapify(input, i-1, input.size());
    }
}

void heapsort(std::vector<int>& input) {
    build_max_heap(input);
    for (std::size_t heap_size = input.size(); heap_size > 1; heap_size--) {
        std::swap(input[0], input[heap_size-1]); // move the maximum to its final position
        max_heapify(input, 0, heap_size-1);
    }
}
