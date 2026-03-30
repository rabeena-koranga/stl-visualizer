#ifndef QUEUE_H
#define QUEUE_H

typedef struct {
    int *data;
    int front;
    int rear;
    int size;
    int capacity;
} Queue;

// Core
Queue* createQueue(int cap);
void destroyQueue(Queue* q);

// Capacity
int sizeQueue(Queue* q);
int isEmptyQueue(Queue* q);

// Access
int frontElement(Queue* q);

// Modifiers
void enqueue(Queue* q, int val);
int dequeue(Queue* q);

#endif