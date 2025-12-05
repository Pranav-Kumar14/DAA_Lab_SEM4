#include <stdio.h>
#include <stdbool.h>

#define MAX 10000  

bool isPrime[MAX + 1]; 

void sieve() {
    for (int i = 0; i <= MAX; i++)
        isPrime[i] = true;

    isPrime[0] = isPrime[1] = false;

    for (int i = 2; i * i <= MAX; i++) {
        if (isPrime[i]) {
            for (int j = i * i; j <= MAX; j += i)
                isPrime[j] = false;
        }
    }
}

int gcd(int m, int n) {
    int gcd = 1;
    int min = m<n ? m:n;
    for (int i = 2; i <= min; i++) { 
        if (isPrime[i]) { 
            int count_m = 0, count_n = 0;

            while (m % i == 0) {
                count_m++;
                m /= i;
            }

            while (n % i == 0) {
                count_n++;
                n /= i;
            }
            int min_count = count_m < count_n ? count_m : count_n;
            for(int j = 0; j < min_count; j++) {
                gcd *= i;
            }
        }
    }
    
    return gcd;
}

int main() {
    sieve();

    int m, n;
    printf("Enter two numbers: ");
    scanf("%d %d", &m, &n);

    printf("GCD of %d and %d is %d\n", m, n, gcd(m, n));

    return 0;
}
