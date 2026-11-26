#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
#include <thread>
#include <random>
#include <iomanip>
#include <limits>
#include <string>
#include <functional>
#include <cstdlib>

using namespace std;
using namespace chrono;

// =============================================
// SORTING ALGORITHM PERFORMANCE ANALYZER
// =============================================

struct Metrics {
    long long comparisons = 0;
    long long swaps = 0;
    long long writes = 0;
    double executionTime = 0.0;
};

mt19937 rng(
    static_cast<unsigned int>(
        steady_clock::now().time_since_epoch().count()
    )
);

int animationDelay = 35;
bool animationEnabled = true;

using DrawFunction = function<void(
    const vector<int>&, const string&, int, int
)>;

// =============================================
// INPUT AND SCREEN FUNCTIONS
// =============================================

void clearScreen() {
    cout << "\033[2J\033[H";
}

void pauseScreen() {
    cout << "\nPress Enter to continue...";
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    cin.get();
}

void showHeader() {
    cout << "\n";
    cout << "====================================================\n";
    cout << "       SORTING ALGORITHM PERFORMANCE ANALYZER\n";
    cout << "====================================================\n";
}

int getInteger(string message, int minValue, int maxValue) {
    int value;

    while (true) {
        cout << message;

        if (cin >> value &&
            value >= minValue &&
            value <= maxValue) {
            return value;
        }

        cout << "Invalid input! Try again.\n";

        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string algorithmName(int choice) {
    if (choice == 1) return "Quick Sort";
    if (choice == 2) return "Merge Sort";
    return "Heap Sort";
}

// =============================================
// VISUALIZATION
// =============================================

void visualize(
    const vector<int>& arr,
    const string& algorithm,
    const string& action,
    int h1 = -1,
    int h2 = -1
) {
    if (!animationEnabled) return;

    clearScreen();

    cout << "========================================\n";
    cout << "       " << algorithm << "\n";
    cout << "========================================\n";

    cout << "Operation: " << action << "\n\n";

    long long maxValue = 1;

    for (int x : arr) {
        long long value = llabs(static_cast<long long>(x));
        maxValue = max(maxValue, value);
    }

    const int maxWidth = 35;

    for (int i = 0; i < (int)arr.size(); i++) {

        long long value =
            llabs(static_cast<long long>(arr[i]));

        int barLength = max(
            1,
            static_cast<int>(
                (static_cast<long double>(value) /
                 maxValue) * maxWidth
            )
        );

        if (i == h1 || i == h2)
            cout << "\033[1;33m";
        else
            cout << "\033[0m";

        cout << setw(3) << i << " | ";

        for (int j = 0; j < barLength; j++)
            cout << "#";

        cout << " " << arr[i] << "\033[0m\n";
    }

    cout << "\nYellow = Active elements\n";

    this_thread::sleep_for(
        milliseconds(animationDelay)
    );
}

// =============================================
// QUICK SORT
// =============================================

int partitionArray(
    vector<int>& arr,
    int low,
    int high,
    Metrics& m,
    const DrawFunction& draw
) {
    uniform_int_distribution<int> dist(low, high);

    int pivotIndex = dist(rng);

    if (pivotIndex != high) {
        swap(arr[pivotIndex], arr[high]);
        m.swaps++;
        m.writes += 2;

        draw(arr, "Moving Pivot", pivotIndex, high);
    }

    int pivot = arr[high];
    int i = low - 1;

    for (int j = low; j < high; j++) {

        m.comparisons++;

        if (arr[j] <= pivot) {

            i++;

            if (i != j) {
                swap(arr[i], arr[j]);
                m.swaps++;
                m.writes += 2;
            }

            draw(arr, "Comparing Elements", i, j);
        }
    }

    if (i + 1 != high) {
        swap(arr[i + 1], arr[high]);
        m.swaps++;
        m.writes += 2;
    }

    draw(arr, "Pivot Placed", i + 1, high);

    return i + 1;
}

void quickSort(
    vector<int>& arr,
    int low,
    int high,
    Metrics& m,
    const DrawFunction& draw
) {
    if (low < high) {

        int pi = partitionArray(
            arr, low, high, m, draw
        );

        quickSort(arr, low, pi - 1, m, draw);
        quickSort(arr, pi + 1, high, m, draw);
    }
}

// =============================================
// MERGE SORT
// =============================================

void mergeArray(
    vector<int>& arr,
    int left,
    int mid,
    int right,
    Metrics& m,
    const DrawFunction& draw
) {
    vector<int> L(
        arr.begin() + left,
        arr.begin() + mid + 1
    );

    vector<int> R(
        arr.begin() + mid + 1,
        arr.begin() + right + 1
    );

    int i = 0, j = 0, k = left;

    while (i < (int)L.size() &&
           j < (int)R.size()) {

        m.comparisons++;

        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        }
        else {
            arr[k] = R[j];
            j++;
        }

        m.writes++;

        draw(arr, "Merging Elements", k, -1);
        k++;
    }

    while (i < (int)L.size()) {

        arr[k] = L[i];

        i++;
        k++;

        m.writes++;

        draw(arr, "Copying Left Elements", k - 1, -1);
    }

    while (j < (int)R.size()) {

        arr[k] = R[j];

        j++;
        k++;

        m.writes++;

        draw(arr, "Copying Right Elements", k - 1, -1);
    }
}

void mergeSort(
    vector<int>& arr,
    int left,
    int right,
    Metrics& m,
    const DrawFunction& draw
) {
    if (left < right) {

        int mid = left + (right - left) / 2;

        mergeSort(arr, left, mid, m, draw);

        mergeSort(arr, mid + 1, right, m, draw);

        mergeArray(
            arr, left, mid, right, m, draw
        );
    }
}

// =============================================
// HEAP SORT
// =============================================

void heapify(
    vector<int>& arr,
    int n,
    int i,
    Metrics& m,
    const DrawFunction& draw
) {
    int largest = i;

    int left = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n) {

        m.comparisons++;

        if (arr[left] > arr[largest])
            largest = left;
    }

    if (right < n) {

        m.comparisons++;

        if (arr[right] > arr[largest])
            largest = right;
    }

    if (largest != i) {

        swap(arr[i], arr[largest]);

        m.swaps++;
        m.writes += 2;

        draw(arr, "Heapifying", i, largest);

        heapify(
            arr, n, largest, m, draw
        );
    }
}

void heapSort(
    vector<int>& arr,
    Metrics& m,
    const DrawFunction& draw
) {
    int n = (int)arr.size();

    // Build Max Heap
    for (int i = n / 2 - 1; i >= 0; i--) {

        heapify(arr, n, i, m, draw);
    }

    // Extract Maximum Elements
    for (int i = n - 1; i > 0; i--) {

        swap(arr[0], arr[i]);

        m.swaps++;
        m.writes += 2;

        draw(arr, "Extracting Maximum", 0, i);

        heapify(arr, i, 0, m, draw);
    }
}

// =============================================
// SORTING EXECUTION AND TIME MEASUREMENT
// =============================================

void executeSort(
    vector<int>& arr,
    int choice,
    Metrics& m,
    bool animate
) {
    DrawFunction draw = [&](const vector<int>& a,
                            const string& action,
                            int x, int y) {

        if (animate) {
            visualize(
                a,
                algorithmName(choice),
                action,
                x,
                y
            );
        }
    };

    auto start = high_resolution_clock::now();

    if (choice == 1) {

        quickSort(
            arr, 0, (int)arr.size() - 1, m, draw
        );
    }
    else if (choice == 2) {

        mergeSort(
            arr, 0, (int)arr.size() - 1, m, draw
        );
    }
    else if (choice == 3) {

        heapSort(arr, m, draw);
    }

    auto stop = high_resolution_clock::now();

    m.executionTime =
        duration<double, milli>(stop - start).count();
}

// =============================================
// ARRAY GENERATION
// =============================================

vector<int> generateArray(int n, int type) {

    vector<int> arr(n);

    if (type == 1) {

        uniform_int_distribution<int> dist(1, 1000);

        for (int& x : arr)
            x = dist(rng);
    }

    else if (type == 2) {

        for (int i = 0; i < n; i++)
            arr[i] = i + 1;
    }

    else if (type == 3) {

        for (int i = 0; i < n; i++)
            arr[i] = n - i;
    }

    else {

        for (int i = 0; i < n; i++)
            arr[i] = i + 1;

        if (n > 1) {

            uniform_int_distribution<int> dist(0, n - 1);

            for (int i = 0; i < n / 10 + 1; i++) {

                int a = dist(rng);
                int b = dist(rng);

                swap(arr[a], arr[b]);
            }
        }
    }

    return arr;
}

void printArray(const vector<int>& arr) {

    for (int x : arr)
        cout << x << " ";

    cout << "\n";
}

bool isSorted(const vector<int>& arr) {

    return is_sorted(arr.begin(), arr.end());
}

// =============================================
// PERFORMANCE REPORT
// =============================================

void showReport(
    const string& name,
    const Metrics& m,
    bool sorted
) {
    cout << "\n==========================================\n";
    cout << "             PERFORMANCE REPORT\n";
    cout << "==========================================\n";

    cout << "Algorithm      : " << name << "\n";

    cout << fixed << setprecision(4);

    cout << "Execution Time : "
         << m.executionTime << " ms\n";

    cout << "Comparisons    : "
         << m.comparisons << "\n";

    cout << "Swaps          : "
         << m.swaps << "\n";

    cout << "Array Writes   : "
         << m.writes << "\n";

    cout << "Verification   : "
         << (sorted ? "PASSED" : "FAILED") << "\n";

    cout << "==========================================\n";
}

// =============================================
// CUSTOM ARRAY INPUT
// =============================================

vector<int> getCustomArray() {

    int n = getInteger(
        "Enter array size (2-20): ", 2, 20
    );

    vector<int> arr(n);

    cout << "Enter " << n << " elements:\n";

    for (int i = 0; i < n; i++) {

        while (!(cin >> arr[i])) {

            cout << "Invalid number! Try again: ";

            cin.clear();

            cin.ignore(
                numeric_limits<streamsize>::max(),
                '\n'
            );
        }
    }

    return arr;
}

// =============================================
// SINGLE ALGORITHM VISUALIZATION
// =============================================

void singleSort(int choice) {

    clearScreen();
    showHeader();

    cout << "\nSelected Algorithm: "
         << algorithmName(choice) << "\n";

    cout << "\n1. Random Array\n";
    cout << "2. Already Sorted Array\n";
    cout << "3. Reverse Sorted Array\n";
    cout << "4. Custom Array\n";

    int type = getInteger(
        "\nSelect Input Type: ", 1, 4
    );

    vector<int> original;

    if (type == 4) {

        original = getCustomArray();
    }
    else {

        int n = getInteger(
            "Enter array size (2-20): ", 2, 20
        );

        original = generateArray(n, type);
    }

    cout << "\nOriginal Array: ";
    printArray(original);

    // First run: Animated visualization
    vector<int> visualArray = original;

    Metrics visualMetrics;

    animationEnabled = true;

    executeSort(
        visualArray,
        choice,
        visualMetrics,
        true
    );

    // Second run: Accurate performance measurement
    vector<int> resultArray = original;

    Metrics performanceMetrics;

    animationEnabled = false;

    executeSort(
        resultArray,
        choice,
        performanceMetrics,
        false
    );

    clearScreen();
    showHeader();

    cout << "\nOriginal Array: ";
    printArray(original);

    cout << "\nSorted Array: ";
    printArray(resultArray);

    showReport(
        algorithmName(choice),
        performanceMetrics,
        isSorted(resultArray)
    );

    pauseScreen();
}

// =============================================
// COMPARE ALL ALGORITHMS
// =============================================

void compareAll() {

    clearScreen();
    showHeader();

    int n = getInteger(
        "\nEnter array size (2-10000): ",
        2, 10000
    );

    cout << "\n1. Random Array\n";
    cout << "2. Sorted Array\n";
    cout << "3. Reverse Sorted Array\n";
    cout << "4. Nearly Sorted Array\n";

    int type = getInteger(
        "Select Input Type: ", 1, 4
    );

    vector<int> original = generateArray(n, type);

    Metrics results[3];

    bool verified[3] = {false, false, false};

    animationEnabled = false;

    for (int i = 1; i <= 3; i++) {

        vector<int> arr = original;

        executeSort(
            arr,
            i,
            results[i - 1],
            false
        );

        verified[i - 1] = isSorted(arr);
    }

    clearScreen();
    showHeader();

    cout << "\n              COMPARISON TABLE\n\n";

    cout << left
         << setw(14) << "Algorithm"
         << setw(14) << "Time(ms)"
         << setw(14) << "Comparisons"
         << setw(10) << "Swaps"
         << setw(10) << "Writes"
         << "Status\n";

    cout << string(77, '-') << "\n";

    for (int i = 0; i < 3; i++) {

        cout << left
             << setw(14) << algorithmName(i + 1)
             << setw(14) << fixed << setprecision(4)
             << results[i].executionTime
             << setw(14) << results[i].comparisons
             << setw(10) << results[i].swaps
             << setw(10) << results[i].writes
             << (verified[i] ? "PASSED" : "FAILED")
             << "\n";
    }

    int fastest = 0;

    for (int i = 1; i < 3; i++) {

        if (results[i].executionTime <
            results[fastest].executionTime) {

            fastest = i;
        }
    }

    cout << "\nFastest Algorithm in this test: "
         << algorithmName(fastest + 1) << "\n";

    cout << "\nInput Array Size: " << n << "\n";

    cout << "Note: Execution time may vary between runs.\n";

    pauseScreen();
}

// =============================================
// PERFORMANCE BENCHMARK
// =============================================

void benchmark() {

    clearScreen();
    showHeader();

    int n = getInteger(
        "\nEnter benchmark array size (1000-50000): ",
        1000, 50000
    );

    vector<int> original = generateArray(n, 1);

    Metrics results[3];

    bool verified[3] = {false, false, false};

    animationEnabled = false;

    cout << "\nRunning benchmark...\n";

    for (int i = 1; i <= 3; i++) {

        vector<int> arr = original;

        executeSort(
            arr,
            i,
            results[i - 1],
            false
        );

        verified[i - 1] = isSorted(arr);

        cout << algorithmName(i)
             << " completed.\n";
    }

    cout << "\n========== BENCHMARK RESULTS ==========\n";

    for (int i = 0; i < 3; i++) {

        cout << "\n" << algorithmName(i + 1) << "\n";

        cout << "Execution Time: "
             << fixed << setprecision(4)
             << results[i].executionTime << " ms\n";

        cout << "Comparisons: "
             << results[i].comparisons << "\n";

        cout << "Swaps: "
             << results[i].swaps << "\n";

        cout << "Writes: "
             << results[i].writes << "\n";

        cout << "Verification: "
             << (verified[i] ? "PASSED" : "FAILED")
             << "\n";
    }

    pauseScreen();
}

// =============================================
// ALGORITHM COMPLEXITY ANALYSIS
// =============================================

void complexityInfo() {

    clearScreen();
    showHeader();

    cout << "\n         ALGORITHM COMPLEXITY ANALYSIS\n\n";

    cout << left
         << setw(16) << "Algorithm"
         << setw(15) << "Best Case"
         << setw(15) << "Average"
         << setw(15) << "Worst Case"
         << "\n";

    cout << string(61, '-') << "\n";

    cout << left
         << setw(16) << "Quick Sort"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n^2)"
         << "\n";

    cout << left
         << setw(16) << "Merge Sort"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n log n)"
         << "\n";

    cout << left
         << setw(16) << "Heap Sort"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n log n)"
         << setw(15) << "O(n log n)"
         << "\n";

    cout << "\nSPACE COMPLEXITY\n";

    cout << "Quick Sort : O(log n) average recursion stack\n";
    cout << "Merge Sort : O(n)\n";
    cout << "Heap Sort  : O(1) auxiliary space\n";

    cout << "\nNote: Quick Sort worst-case stack can be O(n).\n";

    pauseScreen();
}

// =============================================
// ANIMATION SETTINGS
// =============================================

void animationSettings() {

    clearScreen();
    showHeader();

    cout << "\nANIMATION SPEED SETTINGS\n\n";

    cout << "1. Fast\n";
    cout << "2. Medium\n";
    cout << "3. Slow\n";

    int speed = getInteger(
        "\nChoose Animation Speed: ", 1, 3
    );

    if (speed == 1)
        animationDelay = 10;

    else if (speed == 2)
        animationDelay = 35;

    else
        animationDelay = 120;

    cout << "\nAnimation speed updated successfully!\n";

    pauseScreen();
}

// =============================================
// MAIN FUNCTION
// =============================================

int main() {

    int choice;

    do {

        clearScreen();
        showHeader();

        cout << "\n";

        cout << "  1. Quick Sort Visualization\n";
        cout << "  2. Merge Sort Visualization\n";
        cout << "  3. Heap Sort Visualization\n";
        cout << "  4. Compare All Algorithms\n";
        cout << "  5. Performance Benchmark\n";
        cout << "  6. Algorithm Complexity Analysis\n";
        cout << "  7. Animation Speed Settings\n";
        cout << "  8. Exit\n";

        cout << "\n========================================\n";

        choice = getInteger(
            "Enter Your Choice: ", 1, 8
        );

        switch (choice) {

            case 1:
                singleSort(1);
                break;

            case 2:
                singleSort(2);
                break;

            case 3:
                singleSort(3);
                break;

            case 4:
                compareAll();
                break;

            case 5:
                benchmark();
                break;

            case 6:
                complexityInfo();
                break;

            case 7:
                animationSettings();
                break;

            case 8:
                cout << "\nThank you for using the analyzer!\n";
                cout << "Goodbye!\n";
                break;
        }

    } while (choice != 8);

    return 0;
}
