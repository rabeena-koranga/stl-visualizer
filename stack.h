#ifndef STACK_H
#define STACK_H

typedef struct {
    int* data;
    int top;
    int capacity;
} Stack;

Stack* stack_create();
void stack_push(Stack* s, int val);
int stack_pop(Stack* s);
int stack_peek(Stack* s);

int stack_size(Stack* s);
int stack_isEmpty(Stack* s);

void stack_destroy(Stack* s);

#endif