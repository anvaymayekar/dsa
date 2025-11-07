#include "postfix.h"

#include <ctype.h>
#include <stdbool.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

int main() {
    char *expressions[] = {"a+b/((d-c)^(5*4))", "a^b^c", "a+b*c",
                           "((a+b)*c-d)/e"};

    char postfix[MAX];

    for (int i = 0; i < 4; i++) {
        printf("Infix:    %s\n", expressions[i]);
        if (infix_to_postfix(expressions[i], postfix)) {
            printf("Postfix:  %s\n\n", postfix);
        } else {
            printf("Error: Invalid expression\n\n");
        }
    }
    return 0;
}

Stack *create_stack() {
    Stack *stack = malloc(sizeof(Stack));
    if (!stack) return NULL;

    stack->capacity = MAX;
    stack->data = malloc(sizeof(char) * stack->capacity);
    if (!stack->data) {
        free(stack);
        return NULL;
    }
    stack->size = 0;
    return stack;
}

void clear_stack(Stack **stack) {
    if (*stack) {
        free((*stack)->data);
        free(*stack);
        *stack = NULL;
    }
}

bool is_empty(Stack *stack) { return stack->size == 0; }

bool is_full(Stack *stack) { return stack->size == stack->capacity; }

bool push(Stack *stack, char element) {
    if (!stack || is_full(stack)) return false;

    stack->data[stack->size++] = element;
    return true;
}
char pop(Stack *stack) {
    if (!stack || is_empty(stack)) return '\0';

    return stack->data[--stack->size];
}

char peek(Stack *stack) {
    if (!stack) return '\0';

    return stack->data[stack->size - 1];
}

int precedence(char op) {
    switch (op) {
        case '^':
            return 3;
        case '*':
        case '/':
            return 2;
        case '+':
        case '-':
            return 1;
        default:
            return 0;
    }
}

bool infix_to_postfix(char *infix, char *postfix) {
    if (!infix || !postfix) return false;
    Stack *stack = create_stack();
    size_t j = 0;
    for (size_t i = 0; *(infix + i); i++) {
        char c = *(infix + i);
        if (isspace(c)) continue;

        if (isalnum(c)) {
            if (j >= MAX - 1) return false;

            *(postfix + j++) = c;
        }

        else if (c == '(') {
            if (!push(stack, c)) return false;
        }

        else if (c == ')') {
            while (!is_empty(stack) && peek(stack) != '(') {
                if (j >= MAX - 1) return false;

                *(postfix + j++) = pop(stack);
            }
            if (is_empty(stack)) return false; /* mismatched parentheses */
            pop(stack);                        /* removes '(' */
        } else if (precedence(c) > 0) {
            /* handle operator precedence and associativity */
            while (!is_empty(stack) &&
                   precedence(peek(stack)) >= precedence(c) && c != '^') {
                char top = peek(stack);
                int top_prec = precedence(top);
                int cur_prec = precedence(c);

                /* pop if: higher precedence OR (same precedence AND
                 * left-associative) */
                if (top_prec > cur_prec || (top_prec == cur_prec && c != '^')) {
                    if (j >= MAX - 1) return false;
                    *(postfix + j++) = pop(stack);
                } else {
                    break;
                }
            }
            if (!push(stack, c)) return false;
        } else {
            return false; /* invalid character */
        }
    }

    /* pop remaining operators */
    while (!is_empty(stack)) {
        char op = pop(stack);
        if (op == '(' || j >= MAX - 1) return false;
        *(postfix + j++) = op;
    }
    *(postfix + j) = '\0';
    clear_stack(&stack);
    return true;
}