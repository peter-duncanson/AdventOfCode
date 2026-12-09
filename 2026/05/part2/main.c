#include "queue.h"
#include "buttons.h"

OpArray ops[NUM_OPS] = {
    &_append,
    &_mult,
    &_div,
    &_repl,
    &_oct,
    &_del
};

Button *get_buttons(const char *puzzle_input);

// const char *puzzle_input = "test/test_1.txt";
const char *puzzle_input = "day_5.txt";

int main(void)
{
    size_t solution = 0;
    bool marked[10000] = { false };

    Button *buttons = get_buttons(puzzle_input);

    Queue *q = queue_create();
    queue_status = queue_enqueue(q, 0);

    while (queue_size(q) != 0)  {
        size_t v = queue_dequeue(q, &queue_status);
        if (queue_status) {
            if (!marked[v]) {
                marked[v] = true;
                solution += v;
                for (Button *p = buttons; p->op != NULL; p++) {
                    size_t w = v;
                    p->op(&w, p->n1, p->n2);
                    if ((w <= 9999) && !marked[w]) {
                        queue_status = queue_enqueue(q, w);
                    }
                }
            } else continue;
        }
    }

    printf("Part 2: %zu\n", solution);

    queue_del(q);
    free(buttons);
    return EXIT_SUCCESS;
}

Button *get_buttons(const char *puzzle_input)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        perror("File puzzle_input failed to open in get_buttons.");
        exit(EXIT_FAILURE);
    }
    int c;
    size_t count_chars = 0;
    size_t op_count = 0;

    while ((c = fgetc(fp)) != EOF) {
        if (c == '[') {
            op_count += 1;
        }
        count_chars++;
    } rewind(fp);

    char buffer[count_chars + 2];
    *buffer = ' ';
    char *p = buffer + 1;
    
    while ((c = fgetc(fp)) != EOF) {
        if (c != '\n' && c != '[' && c != ']') {
            *p++ = c;
        }
    } fclose(fp);
    *p = '\0';
    p = buffer;

    Button *button_array = malloc(sizeof(Button) * (op_count + 1));
    if (button_array == NULL) {
        perror("malloc failed in get_buttons.");
        exit(EXIT_FAILURE);
    }

    for (size_t i = 0; i < op_count; i++) {
        while (*p == ' ') p++;
        if (*p == '*') {
            button_array[i].t = MULT;
            button_array[i].n1 = *(p + 1) - '0';
            button_array[i].n2 = 0;
            button_array[i].op = ops[MULT];
            p += 2;
            continue;
        }
        if (*p == '/') {
            button_array[i].t = DIV;
            button_array[i].n1 = *(p + 1) - '0';
            button_array[i].n2 = 0;
            button_array[i].op = ops[DIV];
            p += 2;
            continue;
        }
        if (*p == 'o') {
            button_array[i].t = OCT;
            button_array[i].n1 = 0;
            button_array[i].n2 = 0;
            button_array[i].op = ops[OCT];
            p += 3;
            continue;
        }
        if (*p == 'b') {
            button_array[i].t = DEL;
            button_array[i].n1 = 0;
            button_array[i].n2 = 0;
            button_array[i].op = ops[DEL];
            p += 4;
            continue;
        }
        if (*p >= '0' && *p <= '9') {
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
    button_array[op_count].op = NULL;
    // debug print
    for (size_t i = 0; i <= op_count; i++) {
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
