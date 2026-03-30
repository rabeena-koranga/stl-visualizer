#include <stdio.h>
#include <stdlib.h>
#include "hashmap.h"

// Hash function
static int hash(int key, int capacity) {
    return (key % capacity + capacity) % capacity;
}

// Create HashNode
HashNode* createHashNode(int key, int value) {
    HashNode* n = (HashNode*)malloc(sizeof(HashNode));

    if(n == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    n->key = key;
    n->value = value;
    n->next = NULL;

    return n;
}

// Resize (rehash)
static void resize(HashMap* m) {
    int oldCapacity = m->capacity;
    HashNode** oldBuckets = m->buckets;

    int newCapacity = oldCapacity * 2;
    HashNode** newBuckets = (HashNode**)malloc(sizeof(HashNode*) * newCapacity);

    if(newBuckets == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for(int i = 0; i < newCapacity; i++) {
        newBuckets[i] = NULL;
    }

    m->buckets = newBuckets;
    m->capacity = newCapacity;
    m->size = 0;

    // Reinsert all elements
    for(int i = 0; i < oldCapacity; i++) {
        HashNode* curr = oldBuckets[i];

        while(curr != NULL) {
            hashmap_put(m, curr->key, curr->value);
            HashNode* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }

    free(oldBuckets);
}

// Create map
HashMap* hashmap_create(int cap) {
    HashMap* m = (HashMap*)malloc(sizeof(HashMap));

    if(m == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    m->capacity = cap;
    m->size = 0;

    m->buckets = (HashNode**)malloc(sizeof(HashNode*) * cap);

    if(m->buckets == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    for(int i = 0; i < cap; i++) {
        m->buckets[i] = NULL;
    }

    return m;
}

// Destroy map
void destroyMap(HashMap* m) {
    if(m == NULL) return;

    for(int i = 0; i < m->capacity; i++) {
        HashNode* curr = m->buckets[i];

        while(curr != NULL) {
            HashNode* temp = curr;
            curr = curr->next;
            free(temp);
        }
    }

    free(m->buckets);
    free(m);
}

// Size
int sizeMap(HashMap* m) {
    return m->size;
}

// hashmap_put (insert/update)
void hashmap_put(HashMap* m, int key, int value) {
    // Resize if load factor > 0.75
    if((float)m->size / m->capacity > 0.75) {
        resize(m);
    }

    int idx = hash(key, m->capacity);

    HashNode* curr = m->buckets[idx];

    // Update if exists
    while(curr != NULL) {
        if(curr->key == key) {
            curr->value = value;
            return;
        }
        curr = curr->next;
    }

    // Insert at head
    HashNode* newHashNode = createHashNode(key, value);
    newHashNode->next = m->buckets[idx];
    m->buckets[idx] = newHashNode;

    m->size++;
}

// Get
int getMap(HashMap* m, int key) {
    int idx = hash(key, m->capacity);

    HashNode* curr = m->buckets[idx];

    while(curr != NULL) {
        if(curr->key == key) {
            return curr->value;
        }
        curr = curr->next;
    }

    return -1;
}

// Contains
int containsKey(HashMap* m, int key) {
    int idx = hash(key, m->capacity);

    HashNode* curr = m->buckets[idx];

    while(curr != NULL) {
        if(curr->key == key) return 1;
        curr = curr->next;
    }

    return 0;
}

// Remove
void removeMap(HashMap* m, int key) {
    int idx = hash(key, m->capacity);

    HashNode* curr = m->buckets[idx];
    HashNode* prev = NULL;

    while(curr != NULL) {
        if(curr->key == key) {
            if(prev == NULL)
                m->buckets[idx] = curr->next;
            else
                prev->next = curr->next;

            free(curr);
            m->size--;
            return;
        }

        prev = curr;
        curr = curr->next;
    }

    printf("Key not found!\n");
}