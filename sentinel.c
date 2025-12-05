#include <stdio.h>

int sentinel_search(int arr[], int n, int key) {
    int last = arr[n - 1];
    arr[n - 1] = key;

    int i = 0;
    while (arr[i] != key) {
        i++;
    }

    arr[n - 1] = last;

    if (i < n - 1 || arr[n - 1] == key) {
        return i;
    } else {
        return -1;
    }
}

int main() {
    int n, key;
    
    printf("Enter the size of the array: ");
    scanf("%d", &n);
    
    int arr[n + 1];

    printf("Enter the array elements: ");
    for (int i = 0; i < n; i++) {
        scanf("%d", &arr[i]);
    }

    printf("Enter the key to search: ");
    scanf("%d", &key);

    int result = sentinel_search(arr, n, key);

    if (result != -1) {
        printf("Element found at index %d\n", result);
    } else {
        printf("Element not found.\n");
    }

    return 0;
}
