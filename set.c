#include <stdio.h>
#include <stdlib.h>
#include "set.h"

#define EMPTY -1
#define DELETED -2

// Hash function
static int hash(int key, int capacity) {
    return (key % capacity + capacity) % capacity;
}

// Resize (rehashing)
static void resize(Set* s) {
    int oldCapacity = s->capacity;
    int* oldTable = s->table;

    int newCapacity = oldCapacity * 2;
    int* newTable = (int*)malloc(sizeof(int) * newCapacity);

    if(newTable == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for(int i = 0; i < newCapacity; i++) {
        newTable[i] = EMPTY;
    }

    s->table = newTable;
    s->capacity = newCapacity;
    s->size = 0;

    // Reinsert elements
    for(int i = 0; i < oldCapacity; i++) {
        if(oldTable[i] != EMPTY && oldTable[i] != DELETED) {
            insertSet(s, oldTable[i]);
        }
    }

    free(oldTable);
}

// Create set
Set* createSet(int cap) {
    Set* s = (Set*)malloc(sizeof(Set));

    if(s == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    s->capacity = cap;
    s->size = 0;

    s->table = (int*)malloc(sizeof(int) * cap);

    if(s->table == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for(int i = 0; i < cap; i++) {
        s->table[i] = EMPTY;
    }

    return s;
}

// Destroy
void destroySet(Set* s) {
    if(s == NULL) return;

    free(s->table);
    free(s);
}

// Size
int sizeSet(Set* s) {
    return s->size;
}

// Empty check
int isEmptySet(Set* s) {
    return s->size == 0;
}

// Contains
int containsSet(Set* s, int val) {
    int idx = hash(val, s->capacity);

    int start = idx;

    while(s->table[idx] != EMPTY) {
        if(s->table[idx] == val)
            return 1;

        idx = (idx + 1) % s->capacity;

        if(idx == start) break;
    }

    return 0;
}

// Insert
void insertSet(Set* s, int val) {
    if(containsSet(s, val)) return;

    // Resize if load factor > 0.7
    if((float)s->size / s->capacity > 0.7) {
        resize(s);
    }

    int idx = hash(val, s->capacity);

    while(s->table[idx] != EMPTY && s->table[idx] != DELETED) {
        idx = (idx + 1) % s->capacity;
    }

    s->table[idx] = val;
    s->size++;
}

// Remove
void removeSet(Set* s, int val) {
    int idx = hash(val, s->capacity);

    int start = idx;

    while(s->table[idx] != EMPTY) {
        if(s->table[idx] == val) {
            s->table[idx] = DELETED;
            s->size--;
            return;
        }

        idx = (idx + 1) % s->capacity;

        if(idx == start) break;
    }

    printf("Element not found!\n");
}