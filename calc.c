#include <ctype.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>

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

int is_str_operator(char* str) {
  return str[0] == '+' || str[0] == '-' || str[0] == '*' || str[0] == '/';
}

char** stack_operations(char* expression) {
  char** tokens = strsplit(expression, 50);

  int i = 0;
  float curr;
  char operation;
  while (tokens[i] != NULL) {
    i++;
  }

  return tokens;
}


int main () {
  char expression[50];
  printf(": ");
  fgets(expression, sizeof(expression), stdin);

  char** stacks = stack_operations(expression);

  free(stacks);
}
