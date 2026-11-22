# Лабораторна робота № 3

## Стеки та черги

**Дисципліна:** Структури даних та алгоритми (СДА)  
**Мова програмування:** С

### Виконав

Студент групи: ІО-61\
Демяненко Сергій Юрійович\
Номер у списку групи: 6

### Перевірив

Русінов Володимир Володимирович

---

## 1. Мета лабораторної роботи

Засвоєння теоретичного матеріалу та набуття практичних навичок реалізації й застосування абстрактних структур даних стек (LIFO — «останнім прийшов, першим вийшов») та черга (FIFO — «першим прийшов, першим вийшов»), а також порівняння двох способів їхньої реалізації — на основі масиву фіксованого розміру та на основі однозв'язного списку.

## 2. Постановка задачі

1. Кожен варіант завдання визначає прикладну задачу (наприклад, перевірку збалансованості дужок, обчислення постфіксного виразу тощо) та структуру(и) даних, потрібну для її розв'язання (стек, чергу, або обидві).
2. Для розв'язання задачі написати **дві програми**, що реалізують ту саму структуру даних двома способами:
   1. на основі **одновимірного масиву фіксованого розміру** (з окремими змінними/індексами для вершини стека або голови й хвоста черги);
   2. на основі **однозв'язного списку** (динамічне виділення пам'яті: вузол зі значенням і вказівником на наступний вузол).

   Прикладна логіка (сама задача варіанта) в обох програмах має бути однаковою — відрізнятися має лише внутрішня реалізація стека/черги.
3. Обидві реалізації мають надавати єдиний узгоджений набір функцій, наприклад для стека: `push`, `pop`, `peek`, `is_empty`, `is_full`; для черги: `enqueue`, `dequeue`, `peek_front`, `is_empty`, `is_full`. Прикладна логіка (`main` і функції задачі) має викликати ці функції однаково незалежно від того, яка реалізація підключена — тобто дві програми відрізняються лише файлом/блоком, де реалізовані самі функції структури даних.
4. Розмір масиву для масивної реалізації взяти самостійно, достатнім для тестових прикладів (наприклад, 50–100 елементів), і оформити як іменовану константу.
5. **Масивна реалізація черги обов'язково має бути кільцевою (циклічною):** після заповнення останньої комірки масиву черга повинна продовжувати використовувати комірки, звільнені операціями `dequeue`, починаючи знову з початку масиву, а не вважати масив вичерпаним.

### Завдання для варіанту 6

| № | Завдання |
| --- | --- |
| 6 | Стеком обчислити значення постфіксного виразу з операціями `+ - * /`, підтримкою унарного мінуса як окремої операції (наприклад, `5 neg 3 +`) та коректною обробкою ділення на нуль. |

## 3. Текст програм

**main.c**

```c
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
```

**structures.h**

```c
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
```

**array_realization.c**

```c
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
```

**linked_list_realization.c**

```c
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
```

## 4. Скріншот

![Screenshot](screenshot.png)

## 5. Висновки

У цій лабораторній роботі я реалізував стек і чергу двома способами - на масиві та на лінкед списку - зі спільним інтерфейсом у `structures.h`. Завдяки цьому калькулятор постфіксних виразів у `main.c` працює з обома реалізаіями без змін у коді та видає однаковий результат. На порожніх структурах обидві програми поводяться однаково: під час виклику `stack_pop` чи `queue_dequeue` виводять повідомлення про помилку та повертають `0`. А от у тесті на 101 елемент, масив зупиняється на 100 елементах (`MAX_SIZE`) і повідомляє про переповнення, тоді як список без проблем додає всі 101 елементів, бо обмежений лише вільною пам'яттю.

За пам'яттю масив одразу виділяє фіксований блок на 100 чисел. Список виділяє пам'ять поступово під кожен новий елемент, але кожен вузол `Node` додатково зберігає вказівник `next` і потребує ручної роботи з паматтю: `malloc` та `free`. Усі основні операції  в обох варіантах працюють за `O(1)` - у масиві використовується кільцевий буфер із `% MAX_SIZE`, а у списку вказівники `top`, `head` та `tail`. Відрізняється лише очищення пам'яті: масив звільняється за `O(1)` одним `free()`, а список - за `O(n)`, бо потрібно в циклі видалити кожен вузол.

Отже, масив краще обирати тоді, коли заздалегідь відомий максимальний розмір даних і не хочется витрачати зайву пам'ять на вказівники. Лінкед список зручніший, де кількість елементів заздалегідь невідома й може сильно зростати під час роботи програми.
