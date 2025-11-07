#include "stack.h"

#include <limits.h>
#include <stdio.h>
#include <stdlib.h>

int main() {
    Stack *st = create_stack(10);
    push(st, 1);
    push(st, 2);
    push(st, 3);
    display(st);
    pop(st);
    display(st);
    printf("%d\n", peek(st));
    clear_stack(st);
    return 0;
}

Stack *create_stack(int capacity) {
    if (capacity <= 0) return NULL;

    if (capacity > MAX) {
        printf("trimming the capacity to %d...\n", MAX);
        capacity = MAX;
    }
    Stack *stack = malloc(sizeof(Stack));
    if (!stack) {
        printf("Stack initialization failed!\n");
        return NULL;
    }
    stack->data = malloc(sizeof(int) * capacity);
    if (!stack->data) {
        printf("Stack allocation failed!\n");
        free(stack);
        return NULL;
    }

    stack->capacity = capacity;
    stack->size = 0;
    return stack;
}

void clear_stack(Stack *stack) {
    if (stack) {
        free(stack->data);
        free(stack);
        printf("Cleared stack successfully\n");
        return;
    }
    printf("Failed to clear stack\n");
}

bool is_empty(Stack *stack) { return stack ? (stack->size == 0) : true; }

bool is_full(Stack *stack) {
    return stack ? (stack->capacity == stack->size) : false;
}

bool push(Stack *stack, int element) {
    if (!stack || is_full(stack)) {
        if (stack) printf("Stack Overflow!\n");
        return false;
    }
    stack->data[stack->size++] = element;
    printf("Pushed -> %d\n", element);
    return true;
}

int pop(Stack *stack) {
    if (!stack || is_empty(stack)) {
        if (stack) printf("Stack empty!\n");
        return INT_MIN;
    }
    int value = stack->data[--stack->size];
    printf("Popped -> %d\n", value);
    return value;
}

int peek(Stack *stack) {
    if (!stack || is_empty(stack)) {
        if (stack) printf("Stack is empty!");
        return false;
    }
    return stack->data[stack->size - 1];
}

void display(Stack *stack) {
    if (!stack || is_empty(stack)) {
        if (stack) printf("Stack empty!\n");
        return;
    }
    printf("\nStack:\n");
    for (size_t i = stack->size; i > 0; i--) {
        printf("%d\n", stack->data[i - 1]);
    }
    printf("\n");
}