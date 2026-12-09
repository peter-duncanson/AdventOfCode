#ifndef BUTTONS_H
#define BUTTONS_H

#include <stdlib.h>
#include <stdio.h>

#define NUM_OPS 6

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

// append the value a to the current value.
static void _append(size_t *value, size_t a, size_t b)
{
    if (*value == 0) {
        *value = a;
    } else {
        *value *= 10;   // add a zero the the end of current value
        *value += a;    // append the operand to the end
    }
}

// Multiply the current value by a.
// b is ignored.
static void _mult(size_t *value, size_t a, size_t b)
{
    *value *= a;
}

// integer divide the current value by a.
// b is ignored.
static void _div(size_t *value, size_t a, size_t b)
{
    b = 0;
    if (a == 0) {
        return;
    } else {
        *value /= a;
    }
}

// replace all instances of a in value with b.
static void _repl(size_t *value, size_t a, size_t b)
{
    char buffer[80] = { 0 };
    snprintf(buffer, 80, "%zu", *value);
    for (char *p = buffer; *p != '\0'; p++) {
        if (*p == (char)(a + '0')) {
            *p = (char)(b + '0');
    }
}
    *value = strtoul(buffer, NULL, 10);
}

// convert value to its base 8 representation
// a and ba are ignored
static void _oct(size_t *value, size_t a, size_t b)
{
    char buffer[80] = { 0 };
    snprintf(buffer, 80, "%lo", *value);
    *value = strtoul(buffer, NULL, 10);
}

// delete the last number, press backspace
// a and b are ignored.
static void _del(size_t *value, size_t a, size_t b)
{
    *value /= 10;
}



#endif // BUTTONS_H
