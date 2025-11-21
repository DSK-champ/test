#include <bits/stdc++.h>
using namespace std;

void printArrayBoxed(const vector<int>& arr) {
    for (int x : arr) cout << "[" << x << "]";
    cout << "\n";
}

void countingSort(vector<int>& arr) {
    int n = arr.size();

    cout << "\n--- INPUT ARRAY ---\n";
    printArrayBoxed(arr);

    // 1. Find max element
    int maxVal = *max_element(arr.begin(), arr.end());

    // 2. Count array
    vector<int> count(maxVal + 1, 0);

    cout << "\nSTEP 1: Frequency Count   : ";
    for (int x : arr) count[x]++;
    printArrayBoxed(count);

    // 3. Prefix sum
    cout << "STEP 2: Prefix Sum Array  : ";
    for (int i = 1; i <= maxVal; i++)
        count[i] += count[i - 1];
    printArrayBoxed(count);

    // 4. Output array
    vector<int> output(n);

    cout << "STEP 3: Placing Elements (Right to Left)\n";
    for (int i = n - 1; i >= 0; i--) {
        int num = arr[i];
        int pos = count[num] - 1;

        cout << "Placing " << num << " at index " << pos << "\n";
        output[pos] = num;
        count[num]--;

        
    }

    // 5. Final copy
    arr = output;

    cout << "\n--- STEP 4: FINAL SORTED ARRAY ---\n";
    printArrayBoxed(arr);
}

int main() {
    vector<int> arr = {9, 4, 1, 7, 9, 1, 2, 0};
    countingSort(arr);
    return 0;
}
