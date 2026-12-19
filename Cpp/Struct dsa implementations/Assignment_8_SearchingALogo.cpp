#include <iostream>
#include <vector>
#include <algorithm>
#include <chrono>
using namespace std;
using namespace chrono;

// Linear Search
int linearSearch(vector<int>& arr, int key) {
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

// Binary Search
int binarySearch(vector<int>& arr, int key) {
    int low = 0, high = arr.size() - 1;

    while (low <= high) {
        int mid = low + (high - low) / 2;

        if (arr[mid] == key)
            return mid;
        else if (arr[mid] < key)
            low = mid + 1;
        else
            high = mid - 1;
    }

    return -1;
}

int main() {
    int n, key;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid array size!\n";
        return 0;
    }

    vector<int> arr(n);

    cout << "Enter array elements:\n";
    for (int i = 0; i < n; i++)
        cin >> arr[i];

    cout << "Enter element to search: ";
    cin >> key;

    auto start1 = high_resolution_clock::now();
    int result1 = linearSearch(arr, key);
    auto end1 = high_resolution_clock::now();

    sort(arr.begin(), arr.end());

    auto start2 = high_resolution_clock::now();
    int result2 = binarySearch(arr, key);
    auto end2 = high_resolution_clock::now();

    cout << "\nLinear Search:\n";
    if (result1 != -1)
        cout << "Element found at index: " << result1 << endl;
    else
        cout << "Element not found!\n";

    cout << "Time: "
         << duration_cast<nanoseconds>(end1 - start1).count()
         << " nanoseconds\n";

    cout << "\nBinary Search:\n";
    if (result2 != -1)
        cout << "Element found in sorted array at index: "
             << result2 << endl;
    else
        cout << "Element not found!\n";

    cout << "Time: "
         << duration_cast<nanoseconds>(end2 - start2).count()
         << " nanoseconds\n";

    return 0;
}
