#include <stdio.h>
#include <stdbool.h>

void sieve_of_eratosthenes(int n) {
    bool prime[n + 1];
    for (int i = 0; i <= n; i++)
        prime[i] = true;

    for (int p = 2; p * p <= n; p++) {
        if (prime[p] == true) {
            for (int j = p * p; j <= n; j += p) {
                prime[j] = false;
            }
        }
    }

    printf("Prime numbers up to %d: ", n);
    for (int p = 2; p <= n; p++) {
        if (prime[p])
            printf("%d ", p);
    }
    printf("\n");
}

int main() {
    int n;
    printf("Enter a number: ");
    scanf("%d", &n);

    sieve_of_eratosthenes(n);

    return 0;
}
