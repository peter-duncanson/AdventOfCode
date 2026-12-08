#include "day_5.h"

OpArray ops[NUM_OPS] = {
    &_append,
    &_mult,
    &_div,
    &_repl,
    &_oct,
    &_del
};

void part_one(size_t **permutations, Button *button_array, size_t num_permutes, size_t k, size_t *value)
{
    size_t unique[1000] = { 0 };
    // iterate through the array of permutations
    for (size_t i = 0; i < num_permutes; i++) {

        size_t temp_value = 0;
        // iterate through the current permutation
        for (size_t j = 0; j < k; j++) {
            Button *current_button = button_array + (permutations[i][j]);
            current_button->op(&temp_value, current_button->n1, current_button->n2);
        }
        if (temp_value && !unique[temp_value]) {
            unique[temp_value] = 1;
            printf("%zu\n", temp_value);
            *value += temp_value;
        }
    }
}


// append the value a to the current value.
void _append(size_t *value, size_t a, size_t b)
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
void _mult(size_t *value, size_t a, size_t b)
{
    *value *= a;
}

// integer divide the current value by a.
// b is ignored.
void _div(size_t *value, size_t a, size_t b)
{
    b = 0;
    if (a == 0) {
        return;
    } else {
        *value /= a;
    }
}

// replace all instances of a in value with b.
void _repl(size_t *value, size_t a, size_t b)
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
void _oct(size_t *value, size_t a, size_t b)
{
    char buffer[80] = { 0 };
    snprintf(buffer, 80, "%lo", *value);
    *value = strtoul(buffer, NULL, 10);
}

// delete the last number, press backspace
// a and b are ignored.
void _del(size_t *value, size_t a, size_t b)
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
            *op_count += 1;
        }
        count_chars++;
    } rewind(fp);

    // declare buffer array with the total amount of chars in the input.
    // Will always have extra room.
    // set the first character in the buffer as a space in order to have
    // a space before each operation.
    char buffer[count_chars + 2];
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

    printf("%s\n", buffer);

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
        if (*p >= '0' && *p <= '9') {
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
    for (size_t i = 0; i < *op_count; i++) {
        printf("Button %zu @ %p:\nType: %d\nn1: %zu\nn2: %zu\nop: %p\n-----------------\n",
                i,
                &button_array[i],
                button_array[i].t,
                button_array[i].n1,
                button_array[i].n2,
                button_array[i].op);
    }

    return button_array;
}

void free_button_array(Button *button_array)
{
    free(button_array);
    puts("button array free");
}

void free_permutations(size_t **permutations, size_t op_count)
{
    for (size_t i = 0; i < op_count; i++) {
        free(permutations[i]);
    }
    free(permutations);
    puts("permutations free");
}

// takes a Button * array and returns all permutations
// of length k as a size_t ** array. 
// nPk = n! / (n - k)!
size_t **get_permutes(size_t n, size_t k, size_t *num_permutes)
{
    *num_permutes = _pow(n, k);

    // this array will hold a set of values from 0, 1, ... , n
    // to represent each Button object in the button array.
    size_t *nums = malloc(sizeof(size_t) * n);
    if (nums == NULL) {
        perror("failed allocatiing nums in get_permutes()");
        exit(EXIT_FAILURE);
    }
    for (size_t i = 0; i < n; i++) {
        nums[i] = i;
    }

    size_t **permutations = malloc(sizeof(size_t *) * (*num_permutes));
    if (permutations == NULL) {
        perror("allocating permutations failed in get_permutes()");
        exit(EXIT_FAILURE);
    }

    // get a permutation for each index of permutations
    for (size_t i = 0; i < *num_permutes; i++) {
        permutations[i] = malloc(sizeof(size_t) * k);
        if (permutations[i] == NULL) {
            perror("allocating element of permutations failed in get_permutes");
            for (size_t j = 0; j < i; j++) {
                free(permutations[j]);
            }
            free(permutations);
            exit(EXIT_FAILURE);
        }
    }

    size_t *current = malloc(sizeof(size_t) * k);
    if (current == NULL) {
        perror("current failed to allocate in get_permutes()");
        exit(EXIT_FAILURE);
    }

    size_t idx = 0;
    _get_permutes_rec(nums, n, k, 0, current, permutations, &idx);

    for (size_t i = 0; i < *num_permutes; i++) {
        for (size_t j = 0; j < k; j++) {
            printf("%zu ", permutations[i][j]);
        }
        puts("");
    }
    free(nums);
    free(current);
    return permutations;
}


// recursive dfs permutation finder
void _get_permutes_rec(
        size_t *nums,
        size_t n,
        size_t k,
        size_t depth,
        size_t *current,
        size_t **permutations,
        size_t *idx
        )
{
    if (depth == k) {
        for (size_t i = 0; i < k; i++) {
            permutations[*idx][i] = current[i];
        }
        (*idx)++;
        return;
    }

    for (size_t i = 0; i < n; i++) {
        current[depth] = nums[i];
        _get_permutes_rec(nums, n, k, depth + 1, current, permutations, idx);
    }
}

size_t _pow(size_t n, size_t k)
{
    size_t result = 1;
    while (k) {
        result *= n;
        k--;
    }
    return result;
}

