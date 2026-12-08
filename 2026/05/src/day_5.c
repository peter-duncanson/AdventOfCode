#include "day_5.h"

OpArray ops[NUM_OPS] = {
    &_append,
    &_mult,
    &_div,
    &_repl,
    &_oct,
    &_del
};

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
    char *p = buffer;
    while (p != NULL) {
        if (*p == (char)(a + 48)) {
            *p = b + 48;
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

// creates an array of Button structures to represent every button
// in the puzzle input.
Button *get_buttons(const char *puzzle_input, size_t *op_count)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        perror("File puzzle_input failed to open in get_buttons.");
        exit(EXIT_FAILURE);
    }
    int c;
    size_t count_chars = 0;
    *op_count = 0;

    // count the number of characters in the input file for the buffer,
    // and count the number op operations for the button arrays
    while ((c = fgetc(fp)) != EOF) {
        if (c == '[') {
            op_count++;
        }
        count_chars++;
    } rewind(fp);

    // declare buffer array with the total amount of chars in the input.
    // Will always have extra room.
    // set the first character in the buffer as a space in order to have
    // a space before each operation.
    char buffer[count_chars];
    *buffer = ' ';
    char *p = buffer + 1;
    
    // add the operations to the buffer without the brackets
    // now they are separated by spaces only
    while ((c = fgetc(fp)) != EOF) {
        if (c != '\n' && c != '[' && c != ']') {
            *p++ = c;
        }
    } fclose(fp);
    *p = '\0';
  
    // set p back to the beginning of the char buffer
    p = buffer;

    // printf("%s\n", buffer);

    Button *button_array = malloc(sizeof(Button) * (*op_count));
    if (button_array == NULL) {
        perror("malloc failed in get_buttons.");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < *op_count; i++) {
        while (*p == ' ') p++;

        // if p points to a * char, the operation is
        // mult and the next char is the value.
        if (*p == '*') {
            button_array[i].t = MULT;
            button_array[i].n1 = *(p + 1) - '0';
            button_array[i].n2 = 0;
            button_array[i].op = ops[MULT];
            p += 2;
            continue;
        }

        // if p points to a / char, the operation
        // is div and the next char is the value.
        if (*p == '/') {
            button_array[i].t = DIV;
            button_array[i].n1 = *(p + 1) - '0';
            button_array[i].n2 = 0;
            button_array[i].op = ops[DIV];
            p += 2;
            continue;
        }

        // if p points to a o char, that means the
        // operation is oct.
        if (*p == 'o') {
            button_array[i].t = OCT;
            button_array[i].n1 = 0;
            button_array[i].n2 = 0;
            button_array[i].op = ops[OCT];
            p += 3;
            continue;
        }

        // if p points to a b char, that means
        // the operation is backspace
        if (*p == 'b') {
            button_array[i].t = DEL;
            button_array[i].n1 = 0;
            button_array[i].n2 = 0;
            button_array[i].op = ops[DEL];
            p += 4;
            continue;
        }

        // if p points to a char represetnation
        // of a digit, the op can be either append 
        // or it can be repl.
        if (*p >= '0' || *p <= '9') {
            // check the next char after, if it is a space,
            // that means the op is append
            // if the next char is -, then the op is repl
            if (*(p + 1) == ' ' || *(p + 1) == '\0') {
                button_array[i].t = APPEND;
                button_array[i].n1 = *p - '0';
                button_array[i].n2 = 0;
                button_array[i].op = ops[APPEND];
                p += 1;
                continue;
            } else if (*(p + 1) == '-') {
                button_array[i].t = REPL;
                button_array[i].n1 = *p - '0';
                button_array[i].n2 = *(p + 3) - '0';
                button_array[i].op = ops[REPL];
                p += 4;
                continue;
            }
        }
    }

    // // debug print
    // for (size_t i = 0; i < op_count; i++) {
    //     printf("Button %zu @ %p:\nType: %d\nn1: %zu\nn2: %zu\nop: %p\n-----------------\n",
    //             i,
    //             &button_array[i],
    //             button_array[i].t,
    //             button_array[i].n1,
    //             button_array[i].n2,
    //             button_array[i].op);
    // }

    return button_array;
}

void free_button_array(Button *button_array)
{
    puts("button array free.");
    free(button_array);
}


// takes a Button * array and returns all permutations
// of length k as a size_t ** array. 
// nPk = n! / (n - k)!
size_t **get_permutes(Button *button_array, size_t n, size_t k)
{
    size_t num_permutes = factorial(n) / factorial(n - k);


}

// recursive dfs permutation finder
static void _get_permutes_rec()
{

}

static size_t factorial(size_t n)
{
    if (n <= 1) return n;
    return n * factorial(n - 1);
}
