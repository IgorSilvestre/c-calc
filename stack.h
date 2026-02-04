#ifndef STACK_H
#define STACK_H

#include <stdlib.h>

// 1. The definition (so calc.c knows the shape of the box)
typedef struct {
    float *data;
    int top;
    int capacity;
} float_stack;

// 2. The function prototypes (the "menu" of available actions)
float_stack* make_float_stack(int capacity);
void push_float_stack(float_stack *s, float x);
float pop_float_stack(float_stack *s);
void free_float_stack(float_stack *s);

#endif