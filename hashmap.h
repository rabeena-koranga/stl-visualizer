#ifndef HASHMAP_H
#define HASHMAP_H

typedef struct HashNode {
    int key;
    int value;
    struct HashNode* next;
} HashNode;

typedef struct {
    HashNode** buckets;
    int capacity;
    int size;
} HashMap;

// Core
HashMap* hashmap_create(int capacity);
void hashmap_put(HashMap* m, int key, int value);

// Fix naming
int getMap(HashMap* m, int key);
int containsKey(HashMap* m, int key);
void removeMap(HashMap* m, int key);
void destroyMap(HashMap* m);

#endif