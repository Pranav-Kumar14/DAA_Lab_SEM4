#include <stdio.h>
#include <stdlib.h>

void selection_sort(int arr[], int n) {
    int min, temp;
    for (int i = 0; i < n - 1; i++) { 
        min = i;
        for (int j = i + 1; j < n; j++) { 
            if (arr[j] < arr[min]) 
                min = j;
        }
        temp = arr[i];
        arr[i] = arr[min];
        arr[min] = temp;     
    }
}

int main() {
    int n;
    printf("Enter the size of the array: ");
    scanf("%d", &n);

    int arr[n]; 
    printf("Enter the array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Unsorted Array: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n"); 

    selection_sort(arr, n);

    printf("After selection sort: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n"); 
}
