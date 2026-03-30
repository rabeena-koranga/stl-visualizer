#ifndef VECTOR_H
#define VECTOR_H

typedef struct {
    int* data;
    int size;
    int capacity;
} Vector;

Vector* vector_create();
void vector_push_back(Vector* v, int val);
void vector_pop_back(Vector* v);
void vector_insert(Vector* v, int index, int val);
void vector_erase(Vector* v, int index);

int vector_size(Vector* v);
int vector_isEmpty(Vector* v);
int vector_get(Vector* v, int index);

void vector_destroy(Vector* v);

#endif