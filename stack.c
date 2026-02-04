#include <stdlib.h>

#include "stack.h"

float_stack* make_float_stack(const int capacity) {
    float_stack *s = malloc(sizeof(float_stack));
    s->data = malloc(capacity * sizeof(float));
    s->top = -1;
    s->capacity = capacity;
    return s;
}

float pop_float_stack(float_stack *s) {
    return s->data[s->top--];
}

void push_float_stack(float_stack *s, const float x) {
    s->data[++s->top] = x;
}

void free_float_stack(float_stack *s) {
    free(s->data); // Free the array first
    free(s);       // Then free the struct
}