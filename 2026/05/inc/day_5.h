#ifndef _DAY_5_H
#define _DAY_5_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

#define NUM_OPS 6

extern size_t value;
extern size_t op_count;

typedef enum {      // Button type
    APPEND,         // 0
    MULT,           // 1
    DIV,            // 2
    REPL,           // 3
    OCT,            // 4
    DEL             // 5
} ButtonType;

typedef struct {
    ButtonType t;
    size_t n1;      // optional, depends on context
    size_t n2;      // optional, depends on context
    void (*op)(size_t *value, size_t a, size_t b);
} Button;


typedef void (*OpArray)(size_t *, size_t, size_t);

static void _append(size_t *value, size_t a, size_t b);
static void _mult(size_t *value, size_t a, size_t b);
static void _div(size_t *value, size_t a, size_t b);
static void _repl(size_t *value, size_t a, size_t b);
static void _oct(size_t *value, size_t a, size_t b);
static void _del(size_t *value, size_t a, size_t b);

Button *get_buttons(const char *puzzle_input);
void free_button_array(Button *button_array);

size_t **get_permutes(Button *button_array, size_t k);
static void _get_permutes_rec();
static size_t factorial(size_t n);


#endif
