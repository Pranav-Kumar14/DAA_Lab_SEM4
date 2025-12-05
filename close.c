#include <stdio.h>

#define SIZE 10
#define EMPTY -1

int hashTable[SIZE];

int hashFunction(int key) {
    return key % SIZE;
}

void insert(int key) {
    int index = hashFunction(key);
    int i = 0;
    while (hashTable[(index + i) % SIZE] != EMPTY) {
        i++;
        if (i == SIZE) {
            printf("Hash table full!\n");
            return;
        }
    }
    hashTable[(index + i) % SIZE] = key;
}

void display() {
    for (int i = 0; i < SIZE; i++) {
        if (hashTable[i] != EMPTY)
            printf("Index %d: %d\n", i, hashTable[i]);
        else
            printf("Index %d: EMPTY\n", i);
    }
}

int main() {
    for (int i = 0; i < SIZE; i++)
        hashTable[i] = EMPTY;

    insert(10);
    insert(20);
    insert(25);
    insert(35);
    insert(15);
    insert(5);

    printf("Closed Hashing Table (Linear Probing):\n");
    display();

    return 0;
}
