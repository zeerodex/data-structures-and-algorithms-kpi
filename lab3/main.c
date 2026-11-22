#include "structures.h"
#include <stdio.h>
#include <string.h>

#define EXPRESSION_MAX_SIZE 256

int evaluate_postfix(int *result) {
  char expr[EXPRESSION_MAX_SIZE];
  printf("Enter a postfix expression: ");

  if (fgets(expr, sizeof(expr), stdin) != NULL) {
    expr[strcspn(expr, "\n")] = '\0';

    stack *s = stack_init();
    if (s == NULL) {
      return 0;
    }

    const char *delimiters = " \n\t";
    char *token = strtok(expr, delimiters);
    while (token != NULL) {

      if (strcmp(token, "+") == 0 || strcmp(token, "-") == 0 ||
          strcmp(token, "*") == 0 || strcmp(token, "/") == 0) {

        if (stack_is_empty(s)) {
          printf("Error: not enough operands for '%s'\n", token);
          stack_destroy(s);
          return 0;
        }
        int b = stack_pop(s);

        if (stack_is_empty(s)) {
          printf("Error: not enough operands for '%s'\n", token);
          stack_destroy(s);
          return 0;
        }
        int a = stack_pop(s);

        int res = 0;
        if (token[0] == '+') {
          res = a + b;
        } else if (token[0] == '-') {
          res = a - b;
        } else if (token[0] == '*') {
          res = a * b;
        } else if (token[0] == '/') {
          if (b == 0) {
            printf("Error: division by zero (%d / 0)\n", a);
            stack_destroy(s);
            return 0;
          }
          res = a / b;
        }

        if (!stack_push(s, res)) {
          stack_destroy(s);
          return 0;
        }

      } else if (strcmp(token, "neg") == 0) {
        if (stack_is_empty(s)) {
          printf("Error: no operands for 'neg'\n");
          stack_destroy(s);
          return 0;
        }

        int n = stack_pop(s);

        if (!stack_push(s, -n)) {
          stack_destroy(s);
          return 0;
        }
      } else {
        int n;
        char extra;
        if (sscanf(token, "%d%c", &n, &extra) != 1) {
          printf("Error: invalid token: %s\n", token);
          stack_destroy(s);
          return 0;
        }

        if (!stack_push(s, n)) {
          stack_destroy(s);
          return 0;
        }
      }

      token = strtok(NULL, delimiters);
    }

    if (stack_is_empty(s)) {
      printf("Error: empty expression\n");
      stack_destroy(s);
      return 0;
    }

    *result = stack_pop(s);

    if (!stack_is_empty(s)) {
      printf("Error: leftover operands remaining on stack\n");
      stack_destroy(s);
      return 0;
    }

    stack_destroy(s);
    return 1;
  }

  return 0;
}

void run_structure_tests(void) {
  stack *s = stack_init();
  queue *q = queue_init();
  if (s == NULL || q == NULL) {
    stack_destroy(s);
    queue_destroy(q);
    return;
  }

  printf("=== Empty Structure ===\n");
  printf("Calling stack_pop on empty stack:\n");
  stack_pop(s);

  printf("Calling queue_dequeue on empty queue:\n");
  queue_dequeue(q);

  printf("=== Overflow check ===\n");
  int pushed = 0;
  for (int i = 0; i < 101; i++) {
    if (stack_push(s, i)) {
      pushed++;
    } else {
      break;
    }
  }
  printf("Successfully pushed: %d elements\n\n", pushed);

  int enqueued = 0;
  for (int i = 0; i < 101; i++) {
    if (queue_enqueue(q, i)) {
      enqueued++;
    } else {
      break;
    }
  }
  printf("Successfully enqueued: %d elements\n\n", enqueued);

  stack_destroy(s);
  queue_destroy(q);
}

int main(int argc, char *argv[]) {
  if (argc == 2 && strcmp(argv[1], "test") == 0) {
    run_structure_tests();
  }

  int result;
  if (evaluate_postfix(&result)) {
    printf("Result: %d\n", result);
  }
}
