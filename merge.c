#include <stdio.h>

// Function to merge two halves and count inversions
int merge(int arr[], int left, int mid, int right) {
    int n1 = mid - left + 1;  // Size of left subarray
    int n2 = right - mid;     // Size of right subarray

    int L[n1], R[n2];  // Temporary arrays

    // Copy data to temp arrays
    for (int i = 0; i < n1; i++)
        L[i] = arr[left + i];
    for (int j = 0; j < n2; j++)
        R[j] = arr[mid + 1 + j];

    int i = 0, j = 0, k = left;  // Initial indices
    int inv_count = 0;  // To store number of inversions

    // Merge the two sorted subarrays
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k] = L[i];
            i++;
        } else {
            arr[k] = R[j];
            j++;
            inv_count += (n1 - i); // Count inversions
        }
        k++;
    }

    // Copy any remaining elements from L[]
    while (i < n1) {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy any remaining elements from R[]
    while (j < n2) {
        arr[k] = R[j];
        j++;
        k++;
    }

    return inv_count;  // Return the inversion count for this merge
}

// Modified mergeSort function to count inversions
int mergeSort(int arr[], int left, int right) {
    int inv_count = 0;
    if (left < right) {
        int mid = left + (right - left) / 2;

        // Count inversions in left half
        inv_count += mergeSort(arr, left, mid);

        // Count inversions in right half
        inv_count += mergeSort(arr, mid + 1, right);

        // Count split inversions
        inv_count += merge(arr, left, mid, right);
    }
    return inv_count;
}

// Function to print an array
void printArray(int arr[], int size) {
    for (int i = 0; i < size; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n");
}

// Main function
int main() {
    int arr[] = {12, 11, 13, 5, 6, 7};
    int size = sizeof(arr) / sizeof(arr[0]);

    printf("Original array: ");
    printArray(arr, size);

    // Count and sort array
    int inversion_count = mergeSort(arr, 0, size - 1);

    printf("Sorted array: ");
    printArray(arr, size);

    printf("Number of inversions: %d\n", inversion_count);

    return 0;
}
