#include <bits/stdc++.h>
using namespace std;

// Print array like [3][1][4]
void printArrayBoxed(const vector<int>& arr) {
    for (int x : arr)
        cout << "[" << setw(3) << x << "]";
    cout << "\n";
}


// Counting sort for a specific digit (exp = 1, 10, 100...)
void countingSortDigit(vector<int>& arr, int exp) {
    int n = arr.size();
    vector<int> output(n);
    vector<int> count(10, 0);     // digits 0-9 only

    cout << "\n----------------------------------------\n";
    cout << "Sorting by digit (exp = " << exp << ")\n";
    cout << "----------------------------------------\n";

    cout << "Input Array: ";
    printArrayBoxed(arr);

    // Step 1: Count occurrences of digits
    for (int x : arr)
        count[(x / exp) % 10]++;

    cout << "\nDigit Frequency (0-9)    : ";
    printArrayBoxed(count);

    // Step 2: Prefix sum (to maintain stability)
    for (int i = 1; i < 10; i++)
        count[i] += count[i - 1];

    cout << "Prefix Sum               : ";
    printArrayBoxed(count);

    // Step 3: Build the output array (right to left)
    cout << "\nPlacing elements (right to left):\n";
    for (int i = n - 1; i >= 0; i--) {
        int digit = (arr[i] / exp) % 10;
        int pos = count[digit] - 1;

        cout << "Placing " << setw(3) << arr[i] << " using digit " << digit 
             << " at index " << pos << "   ";

        output[pos] = arr[i];
        count[digit]--;

        printArrayBoxed(output);
    }

    // Step 4: Copy output → arr
    arr = output;

    cout << "\nOutput after exp = " << exp << " : ";
    printArrayBoxed(arr);
}

void radixSort(vector<int>& arr) {
    cout << "\n========== RADIX SORT START ==========\n";

    int maxVal = *max_element(arr.begin(), arr.end());

    // Apply counting sort to each digit (exp = 1, 10, 100...)
    for (int exp = 1; maxVal / exp > 0; exp *= 10) {
        countingSortDigit(arr, exp);
    }

    cout << "\n========== FINAL SORTED ARRAY ==========\n";
    printArrayBoxed(arr);
}

int main() {
    vector<int> arr = {170, 45, 75, 90, 802, 24, 2, 66};

    radixSort(arr);

    return 0;
}
