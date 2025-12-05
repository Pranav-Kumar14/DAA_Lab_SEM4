#include <stdio.h>

#define MAX 100

void swap(int *a, int *b) {
    int t = *a;
    *a = *b;
    *b = t;
}

// ------------------------
// Bottom-Up Heapify (Heap Construction)
// ------------------------
void heapify_bottom_up(int arr[], int n, int i) {
    int largest = i;
    int left  = 2 * i + 1;
    int right = 2 * i + 2;

    if (left < n && arr[left] > arr[largest]) 
        largest = left;
    if (right < n && arr[right] > arr[largest]) 
        largest = right;

    if (largest != i) {
        swap(&arr[i], &arr[largest]);
        heapify_bottom_up(arr, n, largest);
    }
}

// Build Max Heap using Bottom-Up
void build_heap_bottom_up(int arr[], int n) {
    for (int i = n / 2 - 1; i >= 0; i--)
        heapify_bottom_up(arr, n, i);
}

// ------------------------
// Top-Down Heap Insertion
// ------------------------
void insert_top_down(int heap[], int *size, int key) {
    int i = (*size)++;
    heap[i] = key;

    // Percolate up
    while (i != 0 && heap[(i - 1) / 2] < heap[i]) {
        swap(&heap[i], &heap[(i - 1) / 2]);
        i = (i - 1) / 2;
    }
}

// ------------------------
// Heap Sort
// ------------------------
void heapSort(int arr[], int n) {
    build_heap_bottom_up(arr, n);

    for (int i = n - 1; i > 0; i--) {
        swap(&arr[0], &arr[i]);  // Move max to end
        heapify_bottom_up(arr, i, 0); // Heapify reduced heap
    }
}

// ------------------------
// Display Function
// ------------------------
void printArray(int arr[], int n) {
    for (int i = 0; i < n; i++)
        printf("%d ", arr[i]);
    printf("\n");
}

// ------------------------
// Main Function
// ------------------------
int main() {
    int arr1[MAX], arr2[MAX];
    int n, i;

    printf("Enter number of elements: ");
    scanf("%d", &n);
    printf("Enter elements:\n");
    for (i = 0; i < n; i++) {
        scanf("%d", &arr1[i]);
        arr2[i] = arr1[i]; // Copy for top-down
    }

    printf("\nBottom-Up Heap:\n");
    build_heap_bottom_up(arr1, n);
    printArray(arr1, n);

    printf("\nTop-Down Heap:\n");
    int heap[MAX], size = 0;
    for (i = 0; i < n; i++)
        insert_top_down(heap, &size, arr2[i]);
    printArray(heap, size);

    printf("\nHeap Sort:\n");
    heapSort(arr2, n);
    printArray(arr2, n);

    return 0;
}
