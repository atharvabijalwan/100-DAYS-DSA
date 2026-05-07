// Problem: Count number of inversions using modified merge sort.
// Inversion if i < j and a[i] > a[j].

// Count Inversions using Modified Merge Sort

#include <stdio.h>

long long merge(int arr[], int temp[], int left, int mid, int right) {
    int i = left;      // Left subarray
    int j = mid + 1;   // Right subarray
    int k = left;
    
    long long inv_count = 0;

    // Merge two sorted subarrays
    while (i <= mid && j <= right) {
        if (arr[i] <= arr[j]) {
            temp[k++] = arr[i++];
        } else {
            temp[k++] = arr[j++];

            // Count inversions
            inv_count += (mid - i + 1);
        }
    }

    // Copy remaining elements
    while (i <= mid)
        temp[k++] = arr[i++];

    while (j <= right)
        temp[k++] = arr[j++];

    // Copy back to original array
    for (i = left; i <= right; i++)
        arr[i] = temp[i];

    return inv_count;
}

long long mergeSort(int arr[], int temp[], int left, int right) {
    long long inv_count = 0;

    if (left < right) {
        int mid = (left + right) / 2;

        // Left half
        inv_count += mergeSort(arr, temp, left, mid);

        // Right half
        inv_count += mergeSort(arr, temp, mid + 1, right);

        // Merge and count inversions
        inv_count += merge(arr, temp, left, mid, right);
    }

    return inv_count;
}

int main() {
    int arr[] = {8, 4, 2, 1};
    int n = sizeof(arr) / sizeof(arr[0]);

    int temp[n];

    long long inversions = mergeSort(arr, temp, 0, n - 1);

    printf("Number of inversions = %lld\n", inversions);

    return 0;
}