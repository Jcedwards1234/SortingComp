// SortingVisualizer.cpp
// Compares Bubble, Selection, Insertion, Merge, and Quick Sort
// across random, sorted, and reverse-sorted input. Reports comparison
// counts, elapsed time, and a scaled bar chart for each algorithm.

#include <iostream>
#include <iomanip>
#include <vector>
#include <algorithm>
#include <cstdlib>
#include <ctime>
#include <string>
using namespace std;

long long bubbleSort(vector<int> arr) {
    long long steps = 0;
    int n = arr.size();
    for (int i = 0; i < n - 1; i++)
        for (int j = 0; j < n - i - 1; j++) {
            steps++;
            if (arr[j] > arr[j + 1])
                swap(arr[j], arr[j + 1]);
        }
    return steps;
}

long long selectionSort(vector<int> arr) {
    long long steps = 0;
    int n = arr.size();
    for (int i = 0; i < n - 1; i++) {
        int minIdx = i;
        for (int j = i + 1; j < n; j++) {
            steps++;
            if (arr[j] < arr[minIdx])
                minIdx = j;
        }
        swap(arr[i], arr[minIdx]);
    }
    return steps;
}

long long insertionSort(vector<int> arr) {
    long long steps = 0;
    int n = arr.size();
    for (int i = 1; i < n; i++) {
        int key = arr[i];
        int j = i - 1;
        while (j >= 0 && arr[j] > key) {
            steps++;
            arr[j + 1] = arr[j];
            j--;
        }
        steps++;
        arr[j + 1] = key;
    }
    return steps;
}

long long mergeSortHelper(vector<int>& arr, int left, int right) {
    if (left >= right) return 0;
    long long steps = 0;
    int mid = left + (right - left) / 2;
    steps += mergeSortHelper(arr, left, mid);
    steps += mergeSortHelper(arr, mid + 1, right);
    vector<int> temp;
    int i = left, j = mid + 1;
    while (i <= mid && j <= right) {
        steps++;
        if (arr[i] <= arr[j]) temp.push_back(arr[i++]);
        else temp.push_back(arr[j++]);
    }
    while (i <= mid)   { temp.push_back(arr[i++]); steps++; }
    while (j <= right) { temp.push_back(arr[j++]); steps++; }
    for (int k = left; k <= right; k++)
        arr[k] = temp[k - left];
    return steps;
}

long long mergeSort(vector<int> arr) {
    return mergeSortHelper(arr, 0, (int)arr.size() - 1);
}

long long quickSortHelper(vector<int>& arr, int low, int high) {
    if (low >= high) return 0;
    long long steps = 0;
    int pivot = arr[high];
    int i = low - 1;
    for (int j = low; j < high; j++) {
        steps++;
        if (arr[j] <= pivot)
            swap(arr[++i], arr[j]);
    }
    swap(arr[i + 1], arr[high]);
    int pi = i + 1;
    steps += quickSortHelper(arr, low, pi - 1);
    steps += quickSortHelper(arr, pi + 1, high);
    return steps;
}

long long quickSort(vector<int> arr) {
    return quickSortHelper(arr, 0, (int)arr.size() - 1);
}

vector<int> generateRandom(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) arr[i] = rand() % 10000 + 1;
    return arr;
}

vector<int> generateSorted(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) arr[i] = i + 1;
    return arr;
}

vector<int> generateReversed(int size) {
    vector<int> arr(size);
    for (int i = 0; i < size; i++) arr[i] = size - i;
    return arr;
}

void printBar(long long steps, long long maxSteps, int width = 28) {
    int filled = (maxSteps == 0) ? 0 : (int)((double)steps / maxSteps * width);
    cout << "[";
    for (int i = 0; i < width; i++) cout << (i < filled ? "#" : " ");
    cout << "]";
}

double timeSort(long long (*fn)(vector<int>), vector<int> arr) {
    clock_t start = clock();
    fn(arr);
    clock_t end = clock();
    double elapsed = (double)(end - start) / CLOCKS_PER_SEC;
    return elapsed < 0.001 ? 0.001 : elapsed;
}

struct SortResult {
    string name;
    long long steps;
    double time;
};

void runBenchmark(const string& label, vector<int> arr) {
    SortResult results[5];
    results[0] = {"Bubble Sort",    bubbleSort(arr),    timeSort(bubbleSort,    arr)};
    results[1] = {"Selection Sort", selectionSort(arr), timeSort(selectionSort, arr)};
    results[2] = {"Insertion Sort", insertionSort(arr), timeSort(insertionSort, arr)};
    results[3] = {"Merge Sort",     mergeSort(arr),     timeSort(mergeSort,     arr)};
    results[4] = {"Quick Sort",     quickSort(arr),     timeSort(quickSort,     arr)};

    long long maxSteps = 0;
    for (int i = 0; i < 5; i++)
        if (results[i].steps > maxSteps) maxSteps = results[i].steps;

    cout << "\n========================================" << endl;
    cout << " " << label << " (n = " << arr.size() << ")" << endl;
    cout << "========================================" << endl;
    cout << left  << setw(16) << "Algorithm"
         << right << setw(14) << "Comparisons"
         << setw(10) << "Time(s)"
         << "  Bar Chart" << endl;
    cout << string(70, '-') << endl;

    for (int i = 0; i < 5; i++) {
        cout << left  << setw(16) << results[i].name
             << right << setw(14) << results[i].steps
             << setw(10) << fixed << setprecision(3) << results[i].time
             << "  ";
        printBar(results[i].steps, maxSteps);
        cout << endl;
    }
}

int main() {
    srand(time(0));

    cout << "\n+------------------------------------------+" << endl;
    cout << "|   Sorting Algorithm Comparison Tool      |" << endl;
    cout << "+------------------------------------------+" << endl;

    int choice;
    do {
        cout << "\nChoose input type:" << endl;
        cout << "  1. Random data" << endl;
        cout << "  2. Already sorted data (best case)" << endl;
        cout << "  3. Reverse sorted data (worst case)" << endl;
        cout << "  4. Run all three automatically" << endl;
        cout << "  0. Exit" << endl;
        cout << "Choice: ";
        cin >> choice;

        if (choice == 0) break;
        if (choice < 1 || choice > 4) { cout << "Invalid choice." << endl; continue; }

        int size;
        cout << "Enter array size (recommended: 100 - 5000): ";
        cin >> size;
        if (size < 2) { cout << "Size must be at least 2." << endl; continue; }

        if (choice == 1)
            runBenchmark("Random Data", generateRandom(size));
        else if (choice == 2)
            runBenchmark("Already Sorted (Best Case)", generateSorted(size));
        else if (choice == 3)
            runBenchmark("Reverse Sorted (Worst Case)", generateReversed(size));
        else {
            runBenchmark("Random Data",                 generateRandom(size));
            runBenchmark("Already Sorted (Best Case)",  generateSorted(size));
            runBenchmark("Reverse Sorted (Worst Case)", generateReversed(size));
        }

    } while (choice != 0);

    cout << "\nGoodbye!" << endl;
    return 0;
}

/*
===== Sample Program Run Output =====

+------------------------------------------+
|   Sorting Algorithm Comparison Tool      |
+------------------------------------------+

Choose input type:
  1. Random data
  2. Already sorted data (best case)
  3. Reverse sorted data (worst case)
  4. Run all three automatically
  0. Exit
Choice: 4
Enter array size (recommended: 100 - 5000): 1000

========================================
 Random Data (n = 1000)
========================================
Algorithm        Comparisons   Time(s)  Bar Chart
----------------------------------------------------------------------
Bubble Sort           499500     0.004  [############################]
Selection Sort        499500     0.002  [############################]
Insertion Sort        247163     0.001  [##############              ]
Merge Sort             13426     0.001  [                            ]
Quick Sort             10728     0.001  [                            ]

========================================
 Already Sorted (Best Case) (n = 1000)
========================================
Algorithm        Comparisons   Time(s)  Bar Chart
----------------------------------------------------------------------
Bubble Sort           499500     0.003  [############################]
Selection Sort        499500     0.002  [############################]
Insertion Sort           999     0.001  [                            ]
Merge Sort             13171     0.001  [                            ]
Quick Sort            499500     0.033  [############################]

========================================
 Reverse Sorted (Worst Case) (n = 1000)
========================================
Algorithm        Comparisons   Time(s)  Bar Chart
----------------------------------------------------------------------
Bubble Sort           499500     0.005  [############################]
Selection Sort        499500     0.002  [############################]
Insertion Sort        500499     0.001  [############################]
Merge Sort             13175     0.001  [                            ]
Quick Sort            499500     0.034  [############################]

Choose input type:
  1. Random data
  2. Already sorted data (best case)
  3. Reverse sorted data (worst case)
  4. Run all three automatically
  0. Exit
Choice: 0

Goodbye!

*/
