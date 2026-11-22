#include "structures.h"
#include <stdio.h>
#include <stdlib.h>

#define MAX_SIZE 100

// Stack
struct stack {
  int data[MAX_SIZE];
  int top;
};

stack *stack_init() {
  stack *s = malloc(sizeof(stack));
  if (s == NULL) {
    printf("Error: memory allocation failed\n");
    return NULL;
  }

  s->top = -1;
  return s;
}
void stack_destroy(stack *s) {
  if (s == NULL) {
    return;
  }
  free(s);
}

int stack_is_empty(stack *s) { return s->top == -1; }
int stack_is_full(stack *s) { return s->top == MAX_SIZE - 1; }

int stack_peek(stack *s) {
  if (stack_is_empty(s)) {
    printf("Error: stack is empty\n");
    return 0;
  }
  return s->data[s->top];
}

int stack_push(stack *s, int v) {
  if (stack_is_full(s)) {
    printf("Error: stack is full\n");
    return 0;
  }
  s->top += 1;
  s->data[s->top] = v;
  return 1;
}

int stack_pop(stack *s) {
  if (stack_is_empty(s)) {
    printf("Error: stack is empty\n");
    return 0;
  }
  return s->data[s->top--];
}

// Queue
struct queue {
  int data[MAX_SIZE];
  int head;
  int tail;
  int size;
};

queue *queue_init() {
  queue *q = malloc(sizeof(queue));
  if (q == NULL) {
    printf("Error: memory allocation failed\n");
    return NULL;
  }
  q->head = 0;
  q->tail = 0;
  q->size = 0;
  return q;
}

void queue_destroy(queue *q) {
  if (q == NULL) {
    return;
  }
  free(q);
}

int queue_is_empty(queue *q) { return q->size == 0; }
int queue_is_full(queue *q) { return q->size == MAX_SIZE; }
int queue_peek_front(queue *q) {
  if (queue_is_empty(q)) {
    printf("Error: queue is empty\n");
    return 0;
  } else {
    return q->data[q->head];
  }
}
int queue_enqueue(queue *q, int v) {
  if (queue_is_full(q)) {
    printf("Error: queue is full\n");
    return 0;
  }
  q->data[q->tail] = v;
  q->tail = (q->tail + 1) % MAX_SIZE;
  q->size++;
  return 1;
}
int queue_dequeue(queue *q) {
  if (queue_is_empty(q)) {
    printf("Error: queue is empty\n");
    return 0;
  }
  int v = q->data[q->head];
  q->head = (q->head + 1) % MAX_SIZE;
  q->size--;
  return v;
}
