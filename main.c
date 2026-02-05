#include <ctype.h>
#include <math.h>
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
  while (token != NULL && i < size - 1) {
    token[strcspn(token, "\n")] = 0; // Remove newline
    if (strlen(token) > 0) {
      tokens[i] = token;
      i++;
    }
    token = strtok_r(NULL, " ", &save_ptr);
  };
  tokens[i] = NULL;
  return tokens;
}

int check_string_is_float(char* str) {
  char* end_ptr;
  strtof(str, &end_ptr);
  if (*end_ptr != '\0') return 1;
  return 0;
}

enum character_type {
  CT_NUMBER,
  CT_OPERATOR,
  CT_OPEN_PAREN,
  CT_CLOSE_PAREN,
  CT_OTHER
};

int operator_or_number(char* str) {
  if (str[0] == '(') return CT_OPEN_PAREN;
  if (str[0] == ')') return CT_CLOSE_PAREN;
  if (str[0] == '+' || str[0] == '-' || str[0] == '*' || str[0] == '/' || str[0] == '^') {
    return CT_OPERATOR;
  }
  if (check_string_is_float(str) == 0) {
    return CT_NUMBER;
  }
  return CT_OTHER;
}

int operator_priority(char* str) {
  if (str[0] == '+' || str[0] == '-') return 1;
  if (str[0] == '*' || str[0] == '/') return 2;
  // if (str[0] == '^') return 3;
  return 0;
}

int char_operator_priority(char c) {
  if (c == '+' || c == '-') return 1;
  if (c == '*' || c == '/') return 2;
  if (c == '^') return 3;
  return 0;
}

char* char_to_string(const char c) {
  char* str = malloc(2 * sizeof(char));
  str[0] = c;
  str[1] = '\0';
  return str;
}

str_stack* shunting_yard_algorithm(char** tokens) {
  if (tokens == NULL) return NULL;

  char_stack* op_stack = make_char_stack(MAX_CHARS / 2);
  str_stack* rpn = make_str_stack(MAX_CHARS);

  int i = 0;
  while (tokens[i] != NULL) {
    switch (operator_or_number(tokens[i])) {
      case CT_NUMBER: {
        push_str_stack(rpn, strdup(tokens[i]));
        break;
      }
      case CT_OPERATOR: {
        while (op_stack->top >= 0 && op_stack->data[op_stack->top] != '(' && operator_priority(tokens[i]) <= char_operator_priority(op_stack->data[op_stack->top])) {
          char curr_pop = pop_char_stack(op_stack);
          push_str_stack(rpn, char_to_string(curr_pop));
        }
        push_char_stack(op_stack, tokens[i][0]);
        break;
      }
      case CT_OPEN_PAREN: {
        push_char_stack(op_stack, '(');
        break;
      }
      case CT_CLOSE_PAREN: {
        while (op_stack->top >= 0 && op_stack->data[op_stack->top] != '(') {
          push_str_stack(rpn, char_to_string(pop_char_stack(op_stack)));
        }
        if (op_stack->top >= 0 && op_stack->data[op_stack->top] == '(') {
          pop_char_stack(op_stack);
        }
        break;
      }
      default: break;
    }
    i++;
  }

  while (op_stack->top >= 0) {
    push_str_stack(rpn, char_to_string(pop_char_stack(op_stack)));
  }

  free_char_stack(op_stack);
  return rpn;
}

float calculate_by_char_operator(char op, float num1, float num2) {
  switch (op) {
    case '+': return num1 + num2;
    case '-': return num1 - num2;
    case '*': return num1 * num2;
    case '/': return num1 / num2;
    default: return 0;
  }
}

float eval_RPN(str_stack* rpn) {
  float_stack* result = make_float_stack(MAX_CHARS);
  for (int i = 0; i <= rpn->top; i++) {
    switch (operator_or_number(rpn->data[i])) {
      case CT_NUMBER: push_float_stack(result, atof(rpn->data[i])); break;
      case CT_OPERATOR: {
        float num2 = pop_float_stack(result);
        float num1 = pop_float_stack(result);
        float t = calculate_by_char_operator(rpn->data[i][0], num1, num2);
        push_float_stack(result, t);
        break;
      }
      default: break;
    }
  }
  const float r = pop_float_stack(result);
  free_float_stack(result);
  return r;
}

int main () {
  char expression[MAX_CHARS];
  printf(": ");
  fgets(expression, sizeof(expression), stdin);

  char** tokens = strsplit(expression, MAX_CHARS);
  str_stack* rpn_expression = shunting_yard_algorithm(tokens);

  free(tokens);
  printf("Result: %.2f\n", eval_RPN(rpn_expression));
  for (int i = 0; i <= rpn_expression->top; i++) {
    free(rpn_expression->data[i]);
  }
  free_str_stack(rpn_expression);
}
