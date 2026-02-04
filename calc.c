#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#define MAX_CHARS 50

char** strsplit(char* str, int size) {
  char** tokens = malloc(size * sizeof(char*));

  char* saveptr;
  char* token = strtok_r(str, " ", &saveptr);

  int i = 0;
  while (token != NULL) {
    tokens[i] = token;
    token = strtok_r(nullptr, " ", &saveptr);
    i++;
  };
  return tokens;
}

int check_string_is_number(char* str) {
  char* endptr;
  strtof(str, &endptr);
  if (*endptr != '\0') return 1;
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

char** shunting_yard_algorithm(char** tokens) {
  if (tokens == NULL) return nullptr;

  float* number_stack = malloc(30 * sizeof(float));
  char* op_stack = malloc(30 * sizeof(char));
  char** rpn = malloc(MAX_CHARS * sizeof(char*));

  int i = 0;
  while (tokens[i] != NULL) {
    printf("Token: %s\n", tokens[i]);
    switch (operator_or_number(tokens[i])) {
      default: break;
    }
    i++;
  }

  free(number_stack);
  free(op_stack);
  return rpn;
}


int main () {
  char expression[MAX_CHARS];
  printf(": ");
  fgets(expression, sizeof(expression), stdin);

  char** tokens = strsplit(expression, MAX_CHARS);
  char** rpn_expression = shunting_yard_algorithm(tokens);

  free(tokens);
  free(rpn_expression);
}
