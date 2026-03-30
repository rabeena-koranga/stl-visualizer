// ================= HEADERS =================
#include <stdio.h>
#include <stdlib.h>
#include "stack.h"

// ================= INTERNAL =================
static void resizeStack(Stack* s) {
    if (!s) return;

    s->capacity *= 2;

    int* newData = (int*)realloc(s->data, sizeof(int) * s->capacity);

    if (newData == NULL) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    s->data = newData;
}

// ================= CREATE / DESTROY =================
Stack* stack_create() {
    Stack* s = (Stack*)malloc(sizeof(Stack));

    if (!s) {
        printf("Memory allocation failed!\n");
        exit(1);
    }

    s->capacity = 2;
    s->top = -1;

    s->data = (int*)malloc(sizeof(int) * s->capacity);

    if (!s->data) {
        printf("Memory allocation failed!\n");
        free(s);
        exit(1);
    }

    return s;
}

void stack_destroy(Stack* s) {
    if (!s) return;

    free(s->data);
    free(s);
}

// ================= CAPACITY =================
int stack_size(Stack* s) {
    return s->top + 1;
}

int stack_isEmpty(Stack* s) {
    return s->top == -1;
}

// ================= ACCESS =================
int stack_peek(Stack* s) {
    if (!s || stack_isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }

    return s->data[s->top];
}

// ================= MODIFIERS =================
void stack_push(Stack* s, int val) {
    if (!s) return;

    if (s->top + 1 == s->capacity) {
        resizeStack(s);
    }

    s->data[++s->top] = val;
}

int stack_pop(Stack* s) {
    if (!s || stack_isEmpty(s)) {
        printf("Stack is empty!\n");
        return -1;
    }

    return s->data[s->top--];
}