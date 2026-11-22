#include "structures.h"
#include <stdio.h>
#include <stdlib.h>

typedef struct Node {
  int data;
  struct Node *next;
} Node;

// Stack
struct stack {
  Node *top;
};

stack *stack_init() {
  stack *s = malloc(sizeof(stack));
  if (s == NULL) {
    printf("Error: memory allocation failed\n");
    return NULL;
  }
  s->top = NULL;
  return s;
}

void stack_destroy(stack *s) {
  if (s == NULL) {
    return;
  }
  while (!stack_is_empty(s)) {
    stack_pop(s);
  }
  free(s);
}

int stack_is_empty(stack *s) { return s->top == NULL; }
// Stack on linked list is limited only by avaliable mem
int stack_is_full(stack *s) { return 0; }

int stack_peek(stack *s) {
  if (stack_is_empty(s)) {
    printf("Error: stack is empty\n");
    return 0;
  }
  return s->top->data;
}

int stack_push(stack *s, int v) {
  Node *node = malloc(sizeof(Node));
  if (node == NULL) {
    printf("Error: memory allocation failed\n");
    return 0;
  }
  node->data = v;
  node->next = s->top;
  s->top = node;

  return 1;
}

int stack_pop(stack *s) {
  if (stack_is_empty(s)) {
    printf("Error: stack is empty\n");
    return 0;
  }
  Node *top = s->top;
  int data = top->data;

  s->top = top->next;
  free(top);
  top = NULL;

  return data;
}

// Queue
struct queue {
  Node *head;
  Node *tail;
  int size;
};

queue *queue_init() {
  queue *q = malloc(sizeof(queue));
  if (q == NULL) {
    printf("Error: memory allocation failed\n");
    return NULL;
  }
  q->head = NULL;
  q->tail = NULL;
  q->size = 0;
  return q;
}

void queue_destroy(queue *q) {
  if (q == NULL) {
    return;
  }
  while (!queue_is_empty(q)) {
    queue_dequeue(q);
  }
  free(q);
}

int queue_is_empty(queue *q) { return q->size == 0; }
int queue_is_full(queue *q) { return 0; }

int queue_peek_front(queue *q) {
  if (queue_is_empty(q)) {
    printf("Error: queue is empty\n");
    return 0;
  } else {
    return q->head->data;
  }
}

int queue_enqueue(queue *q, int v) {
  Node *node = malloc(sizeof(Node));
  if (node == NULL) {
    printf("Error: memory allocation failed\n");
    return 0;
  }
  node->data = v;
  node->next = NULL;

  if (queue_is_empty(q)) {
    q->head = node;
    q->tail = node;
  } else {
    q->tail->next = node;
    q->tail = node;
  }

  q->size++;
  return 1;
}

int queue_dequeue(queue *q) {
  if (queue_is_empty(q)) {
    printf("Error: queue is empty\n");
    return 0;
  }

  Node *head = q->head;
  int data = head->data;

  q->head = head->next;
  if (q->head == NULL) {
    q->tail = NULL;
  }

  free(head);
  q->size--;

  return data;
}
