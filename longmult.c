#include <stdio.h>
#include <math.h>

// Function to count the number of digits in a number
int countDigits(int num) {
    int count = 0;
    while (num != 0) {
        num /= 10;
        count++;
    }
    return count;
}

// Function to calculate multiplication using Divide and Conquer
long long multiply(int a, int b) {
    // Base case: If either number is single-digit, multiply directly
    if (a < 10 || b < 10)  
        return (long long)a * b;

    // Determine the maximum number of digits
    int n = fmax(countDigits(a), countDigits(b));
    int m = n / 2; // Split point

    long long power10m = pow(10, m);  // Compute 10^m

    // Splitting the numbers
    int a1 = a / power10m, a0 = a % power10m;
    int b1 = b / power10m, b0 = b % power10m;

    // Compute sub-problems
    long long c2 = multiply(a1, b1);
    long long c0 = multiply(a0, b0);
    long long c1 = multiply(a1 + a0, b1 + b0) - (c2 + c0);

    // Combine results
    return c2 * (power10m * power10m) + c1 * power10m + c0;
}

// Main function
int main() {
    int num1, num2;
    
    // User input
    printf("Enter two numbers to multiply: ");
    scanf("%d %d", &num1, &num2);

    long long result = multiply(num1, num2);
    
    printf("Multiplication of %d and %d using Divide and Conquer is: %lld\n", num1, num2, result);
    
    return 0;
}
