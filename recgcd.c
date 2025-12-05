#include<stdio.h>
#include<stdlib.h>

#define MAX 10

int gcd(int a, int b){
    if(b == 0) return a;
    return gcd(b, a%b);
}

int row_gcd(int arr[MAX], int index){
    if(index == 0) return arr[index];
    return gcd(arr[index], row_gcd(arr, index-1));
}

int main(){
    int m, n;
    printf("Enter the no of rows and columns : ");
    scanf("%d%d", &m, &n);
    int arr[MAX][MAX];
    printf("Enter the array elements : ");
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            scanf("%d", &arr[i][j]);
        }
    }
    printf("Entered array is : \n");
    for(int i=0; i<m; i++){
        for(int j=0; j<n; j++){
            printf("%d\t", arr[i][j]);
        }
        printf("\n");
    }
    for(int i=0; i<m; i++){
        printf("GCD of row %d : %d\n", i+1, row_gcd(arr[i], n-1));
    }
}