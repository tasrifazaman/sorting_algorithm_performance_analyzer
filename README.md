🚀 Sorting Algorithm Performance Analyzer

A C++ based interactive project that visualizes sorting algorithms and analyzes their performance through execution time, comparisons, swaps, and array writes.

This project is developed as part of the Algorithm Lab Course to explore how different sorting algorithms work and compare their efficiency under different input conditions.

📌 Project Overview

The Sorting Algorithm Performance Analyzer is a console-based application that demonstrates and compares three popular sorting algorithms:

- Quick Sort
- Merge Sort
- Heap Sort

It provides step-by-step sorting visualization using console-based animations and generates performance reports to help understand the efficiency of each algorithm.

✨ Key Features

- Interactive Sorting Visualization: Watch sorting operations step by step with animated console output.
- Multiple Sorting Algorithms: Supports Quick Sort, Merge Sort, and Heap Sort.
- Algorithm Comparison: Compare all three algorithms using the same input array.
- Performance Analysis: Measures execution time, number of comparisons, swaps, and array writes.
- Performance Benchmarking: Test sorting performance with larger datasets.
- Multiple Input Types: Generate random, sorted, reverse-sorted, and nearly sorted arrays.
- Custom Array Input: Enter your own array and visualize the sorting process.
- Complexity Analysis: View the best, average, and worst-case time complexities of each algorithm.
- Animation Speed Control: Adjust visualization speed according to your preference.
- Sorting Verification: Automatically checks whether the final array is correctly sorted.

🛠️ Technologies Used

Technology| Purpose
C++| Core programming language
STL| Vector, Algorithm, Random, Functional
Chrono| Execution time measurement
Thread| Animation delay
Random| Random array generation
I/O Manipulation| Formatted performance reports

📚 Algorithms Implemented

1. Quick Sort

- Uses a randomly selected pivot.
- Partitions the array around the pivot.
- Recursively sorts the subarrays.

2. Merge Sort

- Divides the array into smaller subarrays.
- Sorts each subarray recursively.
- Merges the sorted subarrays.

3. Heap Sort

- Builds a Max Heap.
- Repeatedly extracts the maximum element.
- Maintains the heap property using Heapify.

📊 Algorithm Complexity

Algorithm| Best Case| Average Case| Worst Case
Quick Sort| O(n log n)| O(n log n)| O(n²)
Merge Sort| O(n log n)| O(n log n)| O(n log n)
Heap Sort| O(n log n)| O(n log n)| O(n log n)

Space Complexity

Algorithm| Auxiliary Space
Quick Sort| O(log n) average
Merge Sort| O(n)
Heap Sort| O(1)

Note: Quick Sort may require O(n) recursion stack space in the worst case.

📈 Performance Metrics

The application measures four important performance metrics:

- Execution Time: Time required to complete the sorting process (milliseconds).
- Comparisons: Number of element comparisons performed.
- Swaps: Number of element swaps performed.
- Array Writes: Number of array write operations counted by the implementation.

It also verifies whether the resulting array is correctly sorted.

🎮 Application Menu

The application provides the following options:

1. Quick Sort Visualization
2. Merge Sort Visualization
3. Heap Sort Visualization
4. Compare All Algorithms
5. Performance Benchmark
6. Algorithm Complexity Analysis
7. Animation Speed Settings
8. Exit

📥 Input Options

Users can test the algorithms with four different types of input:

- Random Array: Generates random integer values.
- Already Sorted Array: Generates an array in ascending order.
- Reverse Sorted Array: Generates an array in descending order.
- Nearly Sorted Array: Generates an almost sorted array with a few randomly swapped elements.
- Custom Array: Allows users to enter their own values for visualization.

⚙️ How to Run

Step 1: Clone the repository.

git clone YOUR_REPOSITORY_URL

Step 2: Navigate to the project directory.

cd YOUR_PROJECT_FOLDER

Step 3: Compile the C++ source file.

g++ main.cpp -o analyzer -std=c++11

Step 4: Run the application.

./analyzer

For Windows:

analyzer.exe

Requirements:

- C++11 or later compiler
- GCC / MinGW or another compatible C++ compiler
- Terminal supporting ANSI escape sequences for screen clearing and colored visualization

🎯 Learning Outcomes

Through this project, we explored:

- Practical implementation of sorting algorithms.
- Recursive problem-solving techniques.
- Divide and Conquer approach.
- Heap data structure and Heapify operations.
- Algorithm performance measurement.
- Time and space complexity analysis.
- Comparing algorithm efficiency using experimental results.
- C++ STL and standard library functionalities.

🔮 Future Improvements

- Graphical visualization of sorting algorithms.
- Support for additional sorting algorithms.
- Export performance reports to CSV.
- Graph-based performance comparison.
- Multiple test runs with average execution time.

👩‍💻 Project Information

Project Name: Sorting Algorithm Performance Analyzer

Course: Algorithm Lab

Programming Language: C++

Project Type: Academic / Educational Project

## Authors

- **Jafrin Munia** — 20254103213
- **Anataj Khanom Anika** — 20254103216
- **Jannatul Ferdaus Liya** — 20254103241

---

⭐ If you find this project interesting, feel free to explore the code and learn how different sorting algorithms work!

Developed with C++ and a passion for problem-solving.
