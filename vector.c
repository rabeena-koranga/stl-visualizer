#include <stdio.h>
#include <stdlib.h>
#include "vector.h"

// ================= INTERNAL =================
static void resizeVector(Vector* v) {
    if (!v) return;

    int newCapacity = v->capacity * 2;
    int* newData = (int*)realloc(v->data, sizeof(int) * newCapacity);

    if (!newData) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    v->data = newData;
    v->capacity = newCapacity;
}

// ================= CREATE / DESTROY =================
Vector* vector_create() {
    Vector* v = (Vector*)malloc(sizeof(Vector));
    if (!v) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    v->size = 0;
    v->capacity = 2;

    v->data = (int*)malloc(sizeof(int) * v->capacity);
    if (!v->data) {
        printf("Memory allocation failed!\n");
        free(v);
        exit(1);
    }

    return v;
}

void vector_destroy(Vector* v) {
    if (!v) return;

    free(v->data);
    free(v);
}

// ================= CAPACITY =================
int vector_size(Vector* v) {
    return v->size;
}

int vector_isEmpty(Vector* v) {
    return v->size == 0;
}

int vector_capacity(Vector* v) {
    return (v != NULL) ? v->capacity : 0;
}



// ================= ACCESS =================
int vector_get(Vector* v, int index) {
    if (!v || index < 0 || index >= v->size) {
        printf("Index out of bounds!\n");
        return -1;
    }
    return v->data[index];
}

void vector_set(Vector* v, int index, int value) {
    if (!v || index < 0 || index >= v->size) {
        printf("Index out of bounds!\n");
        return;
    }
    v->data[index] = value;
}

// ================= MODIFIERS =================
void vector_push_back(Vector* v, int val) {
    if (!v) return;

    if (v->size == v->capacity) {
        resizeVector(v);
    }

    v->data[v->size++] = val;
}

void vector_pop_back(Vector* v) {
    if (!v || vector_isEmpty(v)) {
        printf("Vector is empty!\n");
        return;
    }

    v->size--;
}

void vector_insert(Vector* v, int index, int val) {
    if (!v || index < 0 || index > v->size) {
        printf("Index out of bounds!\n");
        return;
    }

    if (v->size == v->capacity) {
        resizeVector(v);
    }

    for (int i = v->size; i > index; i--) {
        v->data[i] = v->data[i - 1];
    }

    v->data[index] = val;
    v->size++;
}

void vector_erase(Vector* v, int index) {
    if (!v || index < 0 || index >= v->size) {
        printf("Index out of bounds!\n");
        return;
    }

    for (int i = index; i < v->size - 1; i++) {
        v->data[i] = v->data[i + 1];
    }

    v->size--;
}