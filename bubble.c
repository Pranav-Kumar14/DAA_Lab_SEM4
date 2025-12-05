#include <stdio.h>
#include <stdlib.h>

void bubble_sort(int arr[], int n) {
    int temp, i;
    for(i=0; i<n-1; i++){
        int swapped = 0;
        for(int j=0; j<n-i-1; j++){
            if(arr[j+1]<arr[j]){
                temp = arr[j];
                arr[j] = arr[j+1];
                arr[j+1] = temp;
                swapped = 1;
            }
        }
        if(swapped==0){
            printf("Early termination in %d pass!\n", i+1);
            break;
        }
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

    bubble_sort(arr, n);

    printf("After bubble sort: ");
    for (int i = 0; i < n; i++) {
        printf("%d ", arr[i]);
    }
    printf("\n"); 
}
