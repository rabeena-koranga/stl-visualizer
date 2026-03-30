#ifndef SET_H
#define SET_H

typedef struct {
    int *table;
    int size;
    int capacity;
} Set;

// Core
Set* createSet(int cap);
void destroySet(Set* s);

// Capacity
int sizeSet(Set* s);
int isEmptySet(Set* s);

// Operations
void insertSet(Set* s, int val);
void removeSet(Set* s, int val);
int containsSet(Set* s, int val);

#endif