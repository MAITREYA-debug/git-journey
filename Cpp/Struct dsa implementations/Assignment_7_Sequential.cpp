#include <iostream>
#include <vector>
#include <algorithm>
using namespace std;

// Sequential Search
int sequentialSearch(vector<int> arr, int key) {
    for (int i = 0; i < arr.size(); i++) {
        if (arr[i] == key)
            return i;
    }
    return -1;
}

// Sentinel Search
int sentinelSearch(vector<int> arr, int key) {
    int n = arr.size();

    if (n == 0)
        return -1;

    int last = arr[n - 1];
    arr[n - 1] = key;

    int i = 0;

    while (arr[i] != key)
        i++;

    arr[n - 1] = last;

    if (i < n - 1 || last == key)
        return i;

    return -1;
}

// Binary Search
int binarySearch(vector<int> arr, int key) {
    int low = 0;
    int high = arr.size() - 1;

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

// Fibonacci Search
int fibonacciSearch(vector<int> arr, int key) {
    int n = arr.size();

    int fib2 = 0;
    int fib1 = 1;
    int fib = fib1 + fib2;

    while (fib < n) {
        fib2 = fib1;
        fib1 = fib;
        fib = fib1 + fib2;
    }

    int offset = -1;

    while (fib > 1) {
        int i = min(offset + fib2, n - 1);

        if (arr[i] < key) {
            fib = fib1;
            fib1 = fib2;
            fib2 = fib - fib1;
            offset = i;
        }

        else if (arr[i] > key) {
            fib = fib2;
            fib1 = fib1 - fib2;
            fib2 = fib - fib1;
        }

        else {
            return i;
        }
    }

    if (fib1 && offset + 1 < n &&
        arr[offset + 1] == key)
        return offset + 1;

    return -1;
}

int main() {
    int n, choice, key;

    cout << "Enter number of elements: ";
    cin >> n;

    if (n <= 0) {
        cout << "Invalid array size!\n";
        return 0;
    }

    vector<int> arr(n);

    cout << "Enter array elements:\n";

    for (int i = 0; i < n; i++) {
        cin >> arr[i];
    }

        cout << "\n----- SEARCHING MENU -----\n";
        cout << "1. Sequential Search\n";
        cout << "2. Sentinel Search\n";
        cout << "3. Binary Search\n";   
        cout << "4. Fibonacci Search\n";
        cout << "5. Exit\n";


    do {       
        cout << "Enter your choice: ";
        cin >> choice;

        if (choice >= 1 && choice <= 4) {
            cout << "Enter element to search: ";
            cin >> key;
        }

        int result = -1;

        switch (choice) {
            case 1:
                result = sequentialSearch(arr, key);
                break;

            case 2:
                result = sentinelSearch(arr, key);
                break;

            case 3:
                sort(arr.begin(), arr.end());
                cout << "Sorted array: ";

                for (int x : arr)
                    cout << x << " ";

                cout << endl;
                result = binarySearch(arr, key);
                break;

            case 4:
                sort(arr.begin(), arr.end());
                cout << "Sorted array: ";

                for (int x : arr)
                    cout << x << " ";

                cout << endl;
                result = fibonacciSearch(arr, key);
                break;

            case 5:
                cout << "Exiting program...\n";
                break;

            default:
                cout << "Invalid choice!\n";
        }

        if (choice >= 1 && choice <= 4) {
            if (result != -1)
                cout << "Element found at index: "
                     << result << endl;
            else
                cout << "Element not found!\n";
        }

    } while (choice != 5);

    return 0;
}
