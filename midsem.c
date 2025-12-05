#include <stdio.h>
#include <stdlib.h>

#define MAX 10

int gcd(int a, int b) {
    if (a == 0) return b;
    return gcd(b % a, a);
}

void row_gcd(int arr[MAX][MAX], int m, int n) {
    for (int i = 0; i < m; i++) {
        if (n == 1) {
            printf("GCD of row %d : %d\n", i, arr[i][0]);
            continue;
        }

        int gcdi = arr[i][0];
        for (int j = 1; j < n; j++) {
            gcdi = gcd(gcdi, arr[i][j]);
        }

        printf("GCD of row %d : %d\n", i, gcdi);
    }
}

int main() {
    int m, n;
    printf("Enter the number of rows and columns: ");
    scanf("%d %d", &m, &n);

    if (m > MAX || n > MAX) {
        printf("Error: Maximum size allowed is %d x %d.\n", MAX, MAX);
        return 1;
    }

    int arr[MAX][MAX];

    printf("Enter the array elements:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            scanf("%d", &arr[i][j]);
        }
    }

    printf("Entered array is:\n");
    for (int i = 0; i < m; i++) {
        for (int j = 0; j < n; j++) {
            printf("%d\t", arr[i][j]);
        }
        printf("\n");
    }

    row_gcd(arr, m, n);
    return 0;
}
