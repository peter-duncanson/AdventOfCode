#ifndef __STACK_H
#define __STACK_H

#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>

#define MAX_STACK_SIZE 10000

typedef ssize_t stack_item;

struct stack_node {
    stack_item __value;
    struct stack_node *__prev;
};

typedef struct stack {
    struct stack_node *__top;
    size_t __size;

    bool (*push)(struct stack *self, stack_item new_value);
    bool (*pop)(struct stack *self, stack_item *retr_val);
    bool (*peek)(struct stack *self, stack_item *retr_val);
    bool (*empty)(struct stack *self);
    void (*print)(struct stack *self);
    void (*free)(struct stack *self);
} Stack;


static bool __empty(Stack *s)
{
    return (s->__size == 0);
}

static bool __push(Stack *s, stack_item new_value)
{
    struct stack_node *new = malloc(sizeof(*new));
    if (new == NULL) {
        perror("Failed to push to stack, malloc failed");
        return false;
    }
    if (s->__size == 0) {
        new->__prev = NULL;
    } else {
        new->__prev = s->__top;
    }
    s->__top = new;
    s->__size += 1;
    new->__value = new_value;

    return true;
}

static bool __pop(Stack *s, stack_item *retr_val)
{
    if (s->__size == 0) {
        perror("Attempt to pop from an empty stack");
        return false;
    }
    
    stack_item pop_value = s->__top->__value;
    struct stack_node *old = s->__top;
    s->__top = s->__top->__prev;

    free(old);
    *retr_val = pop_value;
    return true;
}

static bool __peek(Stack *s, stack_item *retr_val)
{
    if (s->__size == 0) {
        perror("Attempt to peek at an empty stack.");
        return false;
    }

    *retr_val = s->__top->__value;
    return true;
}

static void __print_stack(Stack *s)
{
    struct stack_node *p = NULL;
    puts(" --- Stack ---");
    for (p = s->__top; p != NULL; p = p->__prev) {
        printf("%zu\n", p->__value);
    }
}

static void __stack_free(Stack *s)
{
    if (s == NULL) {
        return;
    }
    struct stack_node *temp = s->__top;
    while (temp != NULL) {
        struct stack_node *to_free = temp;
        temp = to_free->__prev;
        free(to_free);
    }

    free(s);
}

static Stack *stack_new(void)
{

    Stack *s = malloc(sizeof(*s) * MAX_STACK_SIZE);
    if (s == NULL) {
        perror("allocation for new stack failed.");
        return NULL;
    }

    s->__size = 0;
    s->__top = NULL;

    s->push = __push;
    s->pop = __pop;
    s->peek = __peek;
    s->free = __stack_free;
    s->print = __print_stack;
    s->empty = __empty;

    return s;
}

#endif /* __STACK_H */
