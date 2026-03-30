#include <stdio.h>
#include <stdlib.h>
#include "queue.h"

// Resize queue (IMPORTANT)
static void resize(Queue* q) {
    int newCapacity = q->capacity * 2;
    int* newData = (int*)malloc(sizeof(int) * newCapacity);

    if(newData == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    // Copy elements in correct order
    for(int i = 0; i < q->size; i++) {
        newData[i] = q->data[(q->front + i) % q->capacity];
    }

    free(q->data);

    q->data = newData;
    q->capacity = newCapacity;
    q->front = 0;
    q->rear = q->size - 1;
}

// Create queue
Queue* createQueue(int cap) {
    Queue* q = (Queue*)malloc(sizeof(Queue));

    if(q == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    q->capacity = cap;
    q->front = 0;
    q->size = 0;
    q->rear = -1;

    q->data = (int*)malloc(sizeof(int) * cap);

    if(q->data == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    return q;
}

// Destroy queue
void destroyQueue(Queue* q) {
    if(q == NULL) return;

    free(q->data);
    free(q);
}

// Size
int sizeQueue(Queue* q) {
    return q->size;
}

// Empty check
int isEmptyQueue(Queue* q) {
    return q->size == 0;
}

// Front element
int frontElement(Queue* q) {
    if(isEmptyQueue(q)) {
        printf("Queue is empty!\n");
        return -1;
    }
    return q->data[q->front];
}

// Enqueue
void enqueue(Queue* q, int val) {
    // Resize if full
    if(q->size == q->capacity) {
        resize(q);
    }

    q->rear = (q->rear + 1) % q->capacity;
    q->data[q->rear] = val;
    q->size++;
}

// Dequeue
int dequeue(Queue* q) {
    if(isEmptyQueue(q)) {
        printf("Queue is empty!\n");
        return -1;
    }

    int val = q->data[q->front];
    q->front = (q->front + 1) % q->capacity;
    q->size--;

    return val;
}