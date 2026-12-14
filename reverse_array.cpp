// Unit 1 Individual Project: In-place array reversal
// Part 1: algorithm | Part 2: complexity analysis (in comments) | Part 3: runtime tracking

#include <iostream>
#include <chrono>
#include <vector>
#include <fstream>
using namespace std;
using namespace std::chrono;

/*
 * PART 1: In-place reversal using two pointers.
 * Swaps the first and last elements, then moves inward until the
 * pointers meet. Only one extra int (temp) is used for swapping.
 *
 * PART 2: Step count (worst case; every case is the same here).
 * Let n = size of the array, and assume n is even for simplicity.
 *
 *   int left = 0;             -> 1 step
 *   int right = n - 1;        -> 1 step
 *   while (left < right)      -> n/2 + 1 steps (last check fails)
 *       int temp = arr[left]; -> n/2 steps
 *       arr[left] = arr[right];-> n/2 steps
 *       arr[right] = temp;    -> n/2 steps
 *       left++;               -> n/2 steps
 *       right--;              -> n/2 steps
 *
 * Total: 1 + 1 + (n/2 + 1) + 5(n/2) = 3n + 3 steps
 * Time complexity: T(n) = 3n + 3, which is O(n).
 *
 * Space complexity: n locations for the array + 4 for the variables
 * n, left, right, and temp = n + 4 locations.
 * Extra (auxiliary) space is constant: O(1), so it is truly in place.
 */
void reverseArray(int arr[], int n) {
    int left = 0;          // index of the front element
    int right = n - 1;     // index of the back element
    while (left < right) {
        int temp = arr[left];    // save front value
        arr[left] = arr[right];  // copy back value to front
        arr[right] = temp;       // put saved value at back
        left++;                  // move front pointer inward
        right--;                 // move back pointer inward
    }
}

// Print an array (used to show the small example)
void printArray(const int arr[], int n) {
    cout << "[";
    for (int i = 0; i < n; i++) {
        cout << arr[i] << (i < n - 1 ? "," : "");
    }
    cout << "]" << endl;
}

/*
 * PART 3: Runtime tracker.
 * A single reversal is far too fast to time reliably, so we reverse
 * the array many times and return the average in microseconds.
 */
double timeReverse(int n, int trials) {
    vector<int> data(n);
    for (int i = 0; i < n; i++) data[i] = i + 1;

    auto start = high_resolution_clock::now();
    for (int t = 0; t < trials; t++) {
        reverseArray(data.data(), n);
    }
    auto stop = high_resolution_clock::now();

    double totalMicro = duration<double, micro>(stop - start).count();
    return totalMicro / trials;  // average per reversal
}

int main() {
    // Part 1 demo: example from the assignment
    int sample[] = {1, 2, 3, 4, 5};
    cout << "Before: "; printArray(sample, 5);
    reverseArray(sample, 5);
    cout << "After:  "; printArray(sample, 5);

    // Part 3: time several input sizes and save to CSV for plotting
    int sizes[] = {500, 1000, 1500, 2000, 2500, 5000, 10000};
    const int trials = 10000;

    ofstream csv("runtimes.csv");
    csv << "n,avg_microseconds\n";
    cout << "\nn, average runtime (microseconds)" << endl;
    for (int n : sizes) {
        double avg = timeReverse(n, trials);
        cout << n << ", " << avg << endl;
        csv << n << "," << avg << "\n";
    }
    csv.close();
    cout << "\nSaved results to runtimes.csv (plot n vs. runtime)." << endl;
    return 0;
}
