#include<stdio.h>

int binary_search(int arr[], int n, int key){
    int low = 0; int high = n-1;
    while(low<=high){
        int mid = low+(high-low)/2;
        if (arr[mid]==key) return mid;
        else if(key<arr[mid]) high = mid-1;
        else low = mid+1;
    }
    return -1;
}

int binary_search_rec(int arr[], int key, int low, int high){
    if(low>high) return -1;
    else{
        int mid = low+(high-low)/2;
        if(arr[mid]==key) return mid;
        else if(key<arr[mid]) return binary_search_rec(arr, key, low, mid-1);
        else return binary_search_rec(arr, key, mid+1, high);
    }
}

int main(){
    int n, key;
    
    printf("Enter the size of the array: ");
    scanf("%d", &n);
    
    int arr[n];

    printf("Enter the sorted array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter the key to search: ");
    scanf("%d", &key);

    int result_iterative = binary_search(arr, n, key);
    int result_recursive = binary_search_rec(arr, key, 0, n-1);


    if (result_iterative != -1) {
        printf("Iterative Binary Search-> \n");
        printf("Element found at index %d\n", result_iterative);
    } else {
        printf("Iterative Binary Search-> \n");
        printf("Element not found.\n");
    }
    if (result_recursive != -1) {
        printf("Recursive Binary Search-> \n");
        printf("Element found at index %d\n", result_recursive);
    } else {
        printf("Recursive Binary Search-> \n");
        printf("Element not found.\n");
    }

    return 0;
}