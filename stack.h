#ifndef STACK_H
#define STACK_H

#include <stdlib.h>

// 1. The definition (so calc.c knows the shape of the box)
typedef struct {
    float *data;
    int top;
    int capacity;
} float_stack;

typedef struct {
    char *data;
    int top;
    int capacity;
} char_stack;

typedef struct {
    char **data;
    int top;
    int capacity;
} str_stack;

// 2. The function prototypes (the "menu" of available actions)
float_stack* make_float_stack(int capacity);
void push_float_stack(float_stack *s, float x);
float pop_float_stack(float_stack *s);
void free_float_stack(float_stack *s);

char_stack* make_char_stack(int capacity);
void push_char_stack(char_stack *s, char x);
char pop_char_stack(char_stack *s);
void free_char_stack(char_stack *s);

str_stack* make_str_stack(int capacity);
void push_str_stack(str_stack *s, char *x);
char* pop_str_stack(str_stack *s);
void free_str_stack(str_stack *s);

#endif