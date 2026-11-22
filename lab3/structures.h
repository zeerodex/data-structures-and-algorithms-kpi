#pragma once

typedef struct stack stack;

stack *stack_init(void);
void stack_destroy(stack *s);
int stack_is_empty(stack *s);
int stack_is_full(stack *s);
int stack_peek(stack *s);
int stack_push(stack *s, int v);
int stack_pop(stack *s);

typedef struct queue queue;

queue *queue_init(void);
void queue_destroy(queue *q);
int queue_is_empty(queue *q);
int queue_is_full(queue *q);
int queue_peek_front(queue *q);
int queue_enqueue(queue *q, int v);
int queue_dequeue(queue *q);
