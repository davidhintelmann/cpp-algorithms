- [2 — Sorting](#2--sorting)
  - [2.1 Bubble sort](#21-bubble-sort)
    - [Diagram](#diagram)
    - [Properties and Time Complexity](#properties-and-time-complexity)
  - [2.2 Insertion Sort](#22-insertion-sort)
    - [Without Templates](#without-templates)
      - [Pseudocode (CLRS style)](#pseudocode-clrs-style)
    - [With Templates](#with-templates)
    - [Properties and Time Complexity](#properties-and-time-complexity-1)
  - [2.3 Merge sort](#23-merge-sort)
    - [Diagrams](#diagrams)
    - [Properties and Time Complexity](#properties-and-time-complexity-2)
  - [2.4 Analyzing Algorithms](#24-analyzing-algorithms)
  - [2.5 Designing Algorithms](#25-designing-algorithms)
  - [2.6 Heapsort](#26-heapsort)
    - [Properties and Time Complexity](#properties-and-time-complexity-3)
  - [2.7 Quicksort](#27-quicksort)
    - [Properties and Time Complexity](#properties-and-time-complexity-4)
  - [Key Takeaways](#key-takeaways)
  - [Sorting Table](#sorting-table)

# 2 — Sorting

This section introduces simple algorithms, their analysis, and the process of designing them.

## 2.1 Bubble sort

See this repo's cpp implementation for [bubble sort](../src/sorting/bubble_sort.cpp)

Bubble sort is one of the simplest sorting algorithms. 
It repeatedly compares adjacent elements and swaps them if they are in the wrong order. 
Each pass "bubbles up" the largest element to its correct position at the end of the array.

Bubble sort is rarely used in practice but is a great educational tool for being introduced to sorting algorithms due to its simplicity.

### Diagram

```mermaid
sequenceDiagram
    participant Array
    participant BubbleSort

    BubbleSort->>Array: Start Bubble Sort
    loop for i = n to 1
        BubbleSort->>Array: Outer loop i
        loop for j = 0 to i-1
            BubbleSort->>Array: Compare arr[j] and arr[j+1]
            alt arr[j] > arr[j+1]
                BubbleSort->>Array: Swap arr[j] and arr[j+1]
            else arr[j] <= arr[j+1]
                BubbleSort->>Array: No Swap
            end
        end
    end
    BubbleSort->>Array: Array is sorted
```

### Properties and Time Complexity
- Stable: Equal elements retain their relative order.
- In-place: Requires no extra memory beyond a few variables.
- Adaptive: With an early-exit optimization, best case becomes O(n).

- Best case: **O(n)** (already sorted, with early exit)
- Worst case: **O(n²)**
- Average case: **O(n²)**
- Space complexity: **O(1)**

## 2.2 Insertion Sort

### Without Templates

See this repo's cpp implementation for [insertion sort](../src/sorting/insertion_sort.cpp)

- A simple, intuitive sorting algorithm.
- Works the way people often sort playing cards:
  - Start with the second card.
  - Insert it into its correct position relative to the first.
  - Continue until all cards are sorted.

#### Pseudocode (CLRS style)

```
INSERTION-SORT(A)
for j = 2 to A.length
key = A[j]
i = j - 1
while i > 0 and A[i] > key
A[i + 1] = A[i]
i = i - 1
A[i + 1] = key
```

### With Templates

See this repo's cpp implementation for [insertion sort](../include/algorithms/sorting.hpp) using templates.

- The function is a template, so it can work with any type of iterator (vectors, lists, arrays, etc.).
- Implements insertion sort, a simple comparison-based sorting algorithm.
- Sorts the elements in-place in ascending order.
- Works with random-access iterators or bidirectional iterators, examples:
  - std::vector
  - std::list
  - std::array
  - std::deque
  - std::string
  - std::span (C++20)
- Fails with forward-only iterators and containers with const iterators, examples:
  - std::set
  - std::map

### Properties and Time Complexity
- Best case: **O(n)** (already sorted)
- Worst case: **O(n²)**
- Average case: **O(n²)**
- Space: **O(1)** (in-place)

## 2.3 Merge sort

See this repo's cpp implementation for [merge sort](../src/sorting/merge_sort.cpp)

Merge Sort is a classic **divide-and-conquer** sorting algorithm.  
It works by recursively splitting an array into halves until each subarray contains a single element, and then merging the subarrays back together in sorted order.  

### Diagrams

```mermaid
graph TD
    A["Unsorted Array"] --> B["Divide into Left Half"]
    A --> C["Divide into Right Half"]

    B --> D["Sort Left Half (recursive)"]
    C --> E["Sort Right Half (recursive)"]

    D --> F["Merge"]
    E --> F["Merge"]

    F --> G["Sorted Array"]
```

The key step in merge sort is the **merge** procedure, which takes two sorted subarrays and combines them into a single sorted array.

```mermaid
sequenceDiagram
    participant Left as Left Subarray (L)
    participant Right as Right Subarray (R)
    participant Array as Original Array (A)

    Note over Left,Right: Both L and R are already sorted

    Left->>Array: Compare L[i] with R[j]
    Right->>Array: Place smaller element into A[k]
    Array-->>Left: Increment i if L[i] chosen
    Array-->>Right: Increment j if R[j] chosen

    loop While elements remain in both L and R
        Left->>Array: Insert next smallest element
        Right->>Array: Insert next smallest element
    end

    opt Remaining elements in L
        Left->>Array: Copy all remaining elements
    end

    opt Remaining elements in R
        Right->>Array: Copy all remaining elements
    end

    Note over Array: Result is a merged, sorted subarray
```

### Properties and Time Complexity

- Best case: **O(n log n)**
- Worst case: **O(n log n)**
- Average case: **O(n log n)**
- Space: **O(n)**
- Stable: **Yes**

## 2.4 Analyzing Algorithms

- **Running time** depends on input size `n`, and often on the input itself.
- We count *primitive operations* (comparisons, moves), each assumed to take constant time (the RAM model).
- We usually quote the **worst case**: it is an upper bound for any input.
- **Asymptotic analysis** (O, Θ, Ω) keeps only the fastest growing term, so `n(n-1)/2` becomes Θ(n²).

[analyzing_algorithms.cpp](../src/foundations/analyzing_algorithms.cpp) counts these operations for two sorts,
and [test_analysis.cpp](../tests/test_analysis.cpp) checks the formulas below:

| Algorithm                    | Comparisons           | Moves                 | Growth     |
| :--------------------------- | :-------------------- | :-------------------- | :--------- |
| Insertion sort, best case    | `n-1`                 | `2(n-1)`              | Θ(n)       |
| Insertion sort, worst case   | `n(n-1)/2`            | `2(n-1) + n(n-1)/2`   | Θ(n²)      |
| Merge sort, `n` a power of 2 | at most `n lg n`      | `2n lg n`             | Θ(n log n) |

Merge sort follows from its recurrence `T(n) = 2T(n/2) + Θ(n)`: there are `lg n` levels of merging, each costing Θ(n).

## 2.5 Designing Algorithms

- Key strategies include:
  - **Divide and Conquer**
  - **Dynamic Programming**
  - **Greedy Methods**
- These form the foundation for the rest of this repo and computer science algorithms in general.

## 2.6 Heapsort

See this repo's cpp implementation for [heapsort](../src/sorting/heapsort.cpp)

Treats the array as a binary **max-heap**, where the children of index `i` are `2i+1` and `2i+2`.

1. Build a max-heap from the array, O(n).
2. Swap the root (the maximum) with the last element of the heap, and shrink the heap by one.
3. Restore the heap from the root, O(log n), and repeat from step 2.

### Properties and Time Complexity
- Best case: **O(n log n)** (distinct elements)
- Worst case: **O(n log n)**
- Average case: **O(n log n)**
- Space: **O(1)** (in-place)
- Stable: **No**

## 2.7 Quicksort

See this repo's cpp implementation for [quicksort](../src/sorting/quicksort.cpp)

A **divide-and-conquer** algorithm which does its work before recursing.

1. Partition the array around a pivot (here, the last element): smaller or equal elements go left, larger go right.
2. The pivot is now in its final position. Sort both sides the same way.

### Properties and Time Complexity
- Best case: **O(n log n)** (balanced partitions)
- Worst case: **O(n²)** (already sorted, or all elements equal)
- Average case: **O(n log n)**
- Space: **O(log n)** (recursing only into the smaller side)
- Stable: **No**

## Key Takeaways

- Insertion Sort is easy to implement and efficient for small arrays.
- Algorithm analysis allows fair comparison independent of hardware.
- Early chapters build the foundation for advanced algorithm design.

## Sorting Table

| Algorithm      |        Worst Case       |    Average Case    |
| :------------- | :---------------------: | -----------------: |
| Insertion sort | $\mathcal{O}(n^2)$      | $\Theta(n^2)$      |
| Merge sort     | $\mathcal{O}(nlog(n))$  | $\Theta(nlog(n))$  |
| Heapsort       | $\mathcal{O}(nlog(n))$  | -                  |
| Quicksort      | $\mathcal{O}(n^2)$      | $\Theta(nlog(n))$  |
| Counting sort  | $\mathcal{O}(k + n)$    | $\Theta(k + n)$    |
| Radix sort     | $\mathcal{O}(d(n + k))$ | $\Theta(d(n + k))$ |
| Bucket sort    | $\mathcal{O}(n^2)$      | $\Theta(n)$        |