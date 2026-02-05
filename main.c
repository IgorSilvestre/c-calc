#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "stack.h"

#define MAX_CHARS 50 // needs to be even

char** strsplit(char* str, int size) {
  char** tokens = malloc(size * sizeof(char*));

  char* save_ptr;
  char* token = strtok_r(str, " ", &save_ptr);

  int i = 0;
  while (token != NULL) {
    tokens[i] = token;
    token = strtok_r(nullptr, " ", &save_ptr);
    i++;
  };
  return tokens;
}

int check_string_is_number(char* str) {
  char* end_ptr;
  strtof(str, &end_ptr);
  if (*end_ptr != '\0') return 1;
  return 0;
}

enum character_type {
  CT_NUMBER,
  CT_OPERATOR,
  CT_OTHER
};

int operator_or_number(char* str) {
  if (str[0] == '+' || str[0] == '-' || str[0] == '*' || str[0] == '/' || str[0] == '(' || str[0] == ')' || str[0] == '^') {
    return CT_OPERATOR;
  }
  if (check_string_is_number(str)) {
    return CT_NUMBER;
  }
  return CT_OTHER;
}

int operator_priority(char* str) {
  if (str[0] == '+' || str[0] == '-') return 1;
  if (str[0] == '*' || str[0] == '/') return 2;
  if (str[0] == '^') return 3;
  return 0;
}

char_stack* shunting_yard_algorithm(char** tokens) {
  if (tokens == NULL) return nullptr;

  char_stack* op_stack = make_char_stack(MAX_CHARS / 2);
  char_stack* rpn = make_char_stack(MAX_CHARS);

  int i = 0;
  while (tokens[i] != NULL) {
    printf("Token: %s\n", tokens[i]);
    switch (operator_or_number(tokens[i])) {
      case CT_NUMBER: push_char_stack(rpn, atof(tokens[i])); break;
      case CT_OPERATOR: {
        if (tokens[i][0] < op_stack->data[op_stack->top]) {
          char curr_pop = pop_char_stack(op_stack);
          push_char_stack(rpn, curr_pop);
        }
        push_char_stack(op_stack, tokens[i][0]);
        break;
      }
      default: break;
    }
    i++;
  }

  free_char_stack(op_stack);
  return rpn;
}


int main () {
  char expression[MAX_CHARS];
  printf(": ");
  fgets(expression, sizeof(expression), stdin);

  char** tokens = strsplit(expression, MAX_CHARS);
  char_stack* rpn_expression = shunting_yard_algorithm(tokens);

  free(tokens);
  free_char_stack(rpn_expression);
}
