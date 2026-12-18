
#include <stdio.h>

#define SIZE 10

int hashTable[SIZE];

void initialize() {
    int i;
    for (i = 0; i < SIZE; i++) {
        hashTable[i] = -1;
    }
}

void insert(int key) {
    int index, i;

    for (i = 0; i < SIZE; i++) {
        index = (key % SIZE + i * i) % SIZE;

        if (hashTable[index] == -1) {
            hashTable[index] = key;
            return;
        }
    }

    printf("Unable to insert %d\n", key);
}

void display() {
    int i;

    printf("\nHash Table:\n");

    for (i = 0; i < SIZE; i++) {
        if (hashTable[i] == -1)
            printf("%d --> Empty\n", i);
        else
            printf("%d --> %d\n", i, hashTable[i]);
    }
}

int main() {
    int n, i, key;

    initialize();

    printf("Enter number of elements: ");
    scanf("%d", &n);

    printf("Enter elements:\n");

    for (i = 0; i < n; i++) {
        scanf("%d", &key);
        insert(key);
    }

    display();

    return 0;
}
