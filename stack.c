#include <stdlib.h>

#include "stack.h"

float_stack* make_float_stack(const int capacity) {
    float_stack *s = malloc(sizeof(float_stack));
    s->data = malloc((capacity + 1) * sizeof(float));
    s->top = -1;
    s->capacity = capacity;
    s->data[0] = 0;
    return s;
}

float pop_float_stack(float_stack *s) {
    float x = s->data[s->top--];
    s->data[s->top + 1] = 0;
    return x;
}

void push_float_stack(float_stack *s, const float x) {
    s->data[++s->top] = x;
    s->data[s->top + 1] = 0;
}

void free_float_stack(float_stack *s) {
    free(s->data); // Free the array first
    free(s);       // Then free the struct
}

char_stack* make_char_stack(const int capacity) {
    char_stack *s = malloc(sizeof(char_stack));
    s->data = malloc((capacity + 1) * sizeof(char));
    s->top = -1;
    s->capacity = capacity;
    s->data[0] = '\0';
    return s;
}

char pop_char_stack(char_stack *s) {
    char x = s->data[s->top--];
    s->data[s->top + 1] = '\0';
    return x;
}

void push_char_stack(char_stack *s, const char x) {
    s->data[++s->top] = x;
    s->data[s->top + 1] = '\0';
}

void free_char_stack(char_stack *s) {
    free(s->data);
    free(s);
}

str_stack* make_str_stack(const int capacity) {
    str_stack *s = malloc(sizeof(str_stack));
    s->data = malloc((capacity + 1) * sizeof(char*));
    s->top = -1;
    s->capacity = capacity;
    s->data[0] = NULL;
    return s;
}

char* pop_str_stack(str_stack *s) {
    char *x = s->data[s->top--];
    s->data[s->top + 1] = NULL;
    return x;
}

void push_str_stack(str_stack *s, char *x) {
    s->data[++s->top] = x;
    s->data[s->top + 1] = NULL;
}

void free_str_stack(str_stack *s) {
    free(s->data);
    free(s);
}