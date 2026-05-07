// Problem: Given n real numbers in [0,1), sort using bucket sort algorithm.
// Distribute into buckets, sort each, concatenate.

// Bucket Sort in C
// Sort n real numbers in range [0,1)

#include <stdio.h>
#include <stdlib.h>

#define NBUCKET 10

// Structure for bucket using linked list
struct Node {
    float data;
    struct Node* next;
};

// Insert node in sorted order
void insertSorted(struct Node** bucket, float value) {
    struct Node* newNode = (struct Node*)malloc(sizeof(struct Node));
    newNode->data = value;
    newNode->next = NULL;

    // Insert at beginning or empty bucket
    if (*bucket == NULL || (*bucket)->data >= value) {
        newNode->next = *bucket;
        *bucket = newNode;
        return;
    }

    struct Node* current = *bucket;

    while (current->next != NULL && current->next->data < value) {
        current = current->next;
    }

    newNode->next = current->next;
    current->next = newNode;
}

// Bucket Sort Function
void bucketSort(float arr[], int n) {
    struct Node* buckets[NBUCKET];

    // Initialize buckets
    for (int i = 0; i < NBUCKET; i++) {
        buckets[i] = NULL;
    }

    // Put array elements into buckets
    for (int i = 0; i < n; i++) {
        int index = arr[i] * NBUCKET;
        insertSorted(&buckets[index], arr[i]);
    }

    // Concatenate buckets into array
    int k = 0;

    for (int i = 0; i < NBUCKET; i++) {
        struct Node* temp = buckets[i];

        while (temp != NULL) {
            arr[k++] = temp->data;
            temp = temp->next;
        }
    }
}

// Print Array
void printArray(float arr[], int n) {
    for (int i = 0; i < n; i++) {
        printf("%.2f ", arr[i]);
    }
    printf("\n");
}

// Driver Code
int main() {
    float arr[] = {0.78, 0.17, 0.39, 0.26, 0.72,
                   0.94, 0.21, 0.12, 0.23, 0.68};

    int n = sizeof(arr) / sizeof(arr[0]);

    printf("Original Array:\n");
    printArray(arr, n);

    bucketSort(arr, n);

    printf("Sorted Array:\n");
    printArray(arr, n);

    return 0;
}