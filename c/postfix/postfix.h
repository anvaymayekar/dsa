#ifndef POSTFIX_H
#define POSTFIX_H
#include <stdbool.h>

#define MAX 100

typedef struct {
    char* data;
    int capacity;
    int size;
} Stack;

/* Stack operations */
Stack* create_stack();
void clear_stack(Stack** stack);
bool is_full(Stack* stack);
bool is_empty(Stack* stack);
bool push(Stack* stack, char element);
char pop(Stack* stack);
char peek(Stack* stack);

/* Infix to postfix */
int precedence(char element);
bool infix_to_postfix(char* infix, char* postfix);

#endif