#ifndef STACK_H
#define STACK_H

#include <stdbool.h>

#define MAX 100

typedef struct {
    int* data;
    int capacity;
    int size;
} Stack;

/* Stack operations */
Stack* create_stack(int capacity);
void clear_stack();
bool is_empty(Stack* size);
bool is_full(Stack* size);
bool push(Stack* stack, int element);
int pop(Stack* stack);
int peek(Stack* stack);
void display(Stack* stack);

#endif