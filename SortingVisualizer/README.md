# Sorting Algorithm Comparison Tool

## What It Does

This program implements five classic sorting algorithms and benchmarks them
head-to-head across three types of input: random data, already-sorted data,
and reverse-sorted data. For each run it reports the number of comparisons
made and the elapsed time, with a scaled bar chart so you can visually
compare how much work each algorithm is doing relative to the others.

---

## How to Compile and Run

```
g++ -o sorter SortingVisualizer.cpp
./sorter
```

You'll be prompted to choose an input type and an array size. Option 4 runs
all three input types back to back, which is the most informative view.

Recommended sizes:
- 500–1000 for a quick run
- 2000–5000 to see the performance gap widen dramatically

---

## The Five Algorithms

### Bubble Sort — O(n²)
Repeatedly steps through the array, comparing adjacent elements and swapping
them if they're out of order. Each full pass "bubbles" the next largest
element to its correct position at the end. Simple to understand, but always
does the maximum number of comparisons regardless of the input — it never
detects that the array is already sorted.

### Selection Sort — O(n²)
Finds the minimum element in the unsorted portion of the array and swaps it
into place, one at a time. Like bubble sort, it always makes the same number
of comparisons no matter what the input looks like. Its main advantage over
bubble sort is fewer swaps.

### Insertion Sort — O(n²) worst case, O(n) best case
Builds the sorted array one element at a time by inserting each new element
into its correct position among the already-sorted elements to its left.
Crucially, if the input is already sorted it does almost zero work —
just one comparison per element. This makes it the best of the simple
algorithms for nearly-sorted data.

### Merge Sort — O(n log n) always
Recursively splits the array in half, sorts each half, and then merges the
two sorted halves together. Because the merge step always touches every
element exactly a predictable number of times, merge sort has the same
performance on random, sorted, and reversed data. It is never surprised by
the input.

### Quick Sort — O(n log n) average, O(n²) worst case
Picks a "pivot" element and partitions the array so everything smaller than
the pivot is on the left and everything larger is on the right, then
recursively sorts the two halves. In the average case it is the fastest
algorithm here in practice. However, when the input is already sorted
(or reverse-sorted), the last-element pivot strategy picks the worst
possible pivot every time, degrading to O(n²) — you will see this
clearly in the output.

---

## What the Output Shows You

### Comparison Count
This is the exact number of times two elements were compared during sorting.
It is a direct, machine-independent measure of how much work each algorithm
did. Unlike timing, it doesn't vary based on your computer's speed.

### Time
Elapsed wall-clock time in seconds. For small arrays most algorithms hit
the 0.001s floor, but as n grows the O(n²) algorithms pull sharply away
from the O(n log n) ones.

### Bar Chart
Each bar is scaled relative to the algorithm that did the most work in
that run. A full bar means most comparisons; a near-empty bar means far
fewer. This makes the efficiency gap immediately visible without having
to mentally compare large numbers.

---

## Key Things to Observe

**Run option 4 with n = 1000 and look at the "Already Sorted" section.**
Insertion sort will show an almost-empty bar (around 999 comparisons).
Quick sort will show a full bar (499,500 comparisons) — the same as
bubble sort. This is the worst case for this pivot strategy, and it
perfectly illustrates why algorithm choice depends on what you know
about your data.

**Compare random vs. reverse-sorted for merge sort.**
The bar and comparison count will be nearly identical. Merge sort is
indifferent to the input because it always splits and merges the same way.

**Watch bubble sort on random data vs. insertion sort.**
Both are O(n²) but insertion sort consistently does roughly half the
comparisons on random data, which is reflected in its shorter bar.

---

## Concepts Practiced

- **Recursion** — merge sort and quick sort are both divide-and-conquer
  recursive algorithms, building directly on the recursion skills from
  Lab 10.
- **Algorithm complexity** — O(n²) vs O(n log n) is no longer an abstract
  concept once you see 499,500 comparisons next to 9,976 for the same array.
- **Best, average, and worst cases** — the three input types show that Big-O
  describes a family of behaviors, not a single number.
- **Pass-by-value for arrays** — each sorting function receives a copy of
  the vector so the original is untouched for the next algorithm to use.
- **Function pointers** — `timeSort` takes a function pointer
  `long long (*fn)(vector<int>)` so the same timing logic works for all
  five algorithms without duplicated code.
- **Structs for grouping data** — `SortResult` bundles the name, step
  count, and time for each algorithm together cleanly.
- **Scaled visualization** — `printBar` normalizes all values to the
  same scale so the chart is always meaningful regardless of the raw numbers.
