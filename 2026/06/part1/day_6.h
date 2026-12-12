#ifndef DAY_6_H
#define DAY_6_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct node {
    size_t value;
    size_t num_nbrs;
    size_t alive_nbrs;
    size_t nbrs[4];
    bool alive;
} Node;

static size_t line_count = 0;

static size_t count_nums(const char *buffer, char c)
{
    size_t count = 1;
    const char *p = buffer;
    do {
        count++;
        p++;
    } while ((p = strchr(p, c)) != NULL);

    return count;
}

static size_t **parse_input(const char *puzzle_input)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        perror("Failed to open file.");
        exit(EXIT_FAILURE);
    }

    int c;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n') {
            line_count++;
        }
    } rewind(fp);

    size_t **lines = (size_t **)malloc(sizeof(size_t *) * line_count);
    if (lines == NULL) {
        perror("Failed to allocate memory for lines.");
        exit(EXIT_FAILURE);
    }

    ssize_t len;
    char *buffer = NULL;
    size_t buffer_size = 80;
    size_t current_line = 0;
    while ((len = getline(&buffer, &buffer_size, fp)) != -1) {
        size_t count = count_nums(buffer, ',');
        size_t *lp = (size_t *)malloc(sizeof(size_t) * (count + 1));
        if (lp == NULL) {
            perror("malloc in getline loop");
            exit(EXIT_FAILURE);
        }

        lines[current_line] = lp;
        lp[0] = count;

        const char *delim = "-,";
        char *root = strtok(buffer, delim);
        lp[1] = strtoul(root, NULL, 10);

        for (size_t i = 2; i < count + 1; i++) {
            root = strtok(NULL, delim);
            lp[i] = strtoul(root, NULL, 10);
        }

        current_line++;
    } fclose(fp);

    free(buffer);

    return lines;
}

static void free_input_array(size_t **lines)
{
    for (size_t i = 0; i < line_count; i++) {
        free(lines[i]);
    }
    free(lines);
}

static size_t find_largest_num(size_t **lines)
{
    size_t largest_num = 0;
    for (size_t i = 0; i < line_count; i++) {
        for (size_t j = 1; j <= lines[i][0]; j++) {
            if (lines[i][j] > largest_num) {
                largest_num = lines[i][j];
            }
        }
    }
    return largest_num;
}

static void print_input(size_t **lines)
{
    for (size_t i = 0; i < line_count; i++) {
        for (size_t j = 1; j <= lines[i][0]; j++) {
            printf("%zu ", lines[i][j]);
        }
        puts("");
    }
}

static void print_lights(Node *lights, size_t num_lights)
{
    for (size_t i = 0; i <= num_lights; i++) {
        printf("-- Light %zu --\nAlive: %d\nNumNbrs: %zu\nAliveNbrs: %zu\nNbrs: ",
                lights[i].value,
                lights[i].alive,
                lights[i].num_nbrs,
                lights[i].alive_nbrs);
        if (lights[i].num_nbrs == 0) {
            puts("None");
        } else {
            for (size_t k = 0; k < lights[i].num_nbrs; k++) {
                printf("%zu ", lights[i].nbrs[k]);
            } puts("");
        }
    }
}

// call on a node when killing it, so that its neighbors
// get their count updated.
static void update_nbrs(Node *lights, size_t light)
{
    for (size_t n = 0; n < lights[light].num_nbrs; n++) {
        size_t neighbor = lights[light].nbrs[n];
        lights[neighbor].alive_nbrs--;
    }
}


#endif // DAY_6_H
