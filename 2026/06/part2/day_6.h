#ifndef DAY_6_H
#define DAY_6_H

#include <stdlib.h>
#include <stdio.h>
#include <string.h>
#include <stdbool.h>

typedef struct light_node {
    size_t id;
    size_t num_nbrs;
    size_t alive_nbrs;
    size_t nbrs[4];
    size_t i;
    size_t j;
    bool alive;
    bool placed;
} Light;

typedef struct point {
    int id;
    int i;
    int j;
} Point;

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

static size_t find_start(Light *lights, size_t num_lights)
{
    size_t failed = 0;
    for (size_t i = 0; i <= num_lights; i++) {
        if (lights[i].num_nbrs == 2) {
            return i;
        }
    }
    return failed;
}

static void init_lights_array(Light *lights, size_t num_lights)
{
    for (size_t i = 0; i <= num_lights; i++) {
        lights[i].id = i;
        lights[i].num_nbrs = 0;
        lights[i].alive_nbrs = 0;
        lights[i].i = 0;
        lights[i].j = 0;
        lights[i].alive = false;
        lights[i].placed = false;
        // to_die[i] = false;
    }
}

static void set_lights_array(Light *lights, size_t **lines, size_t num_lights)
{
    for (size_t i = 0; i < line_count; i++) {
        size_t r = lines[i][1];
        lights[r].alive = true;
        for (size_t j = 2; j <= lines[i][0]; j++) {
            size_t l = lines[i][j];
            lights[r].nbrs[lights[r].num_nbrs++] = l;
            lights[r].alive_nbrs++;
            lights[l].nbrs[lights[l].num_nbrs++] = r;
            lights[l].alive_nbrs++;
            lights[l].alive = true;
        }
    }
}

static size_t get_side_length(Light *lights, size_t max_lights)
{
    size_t start = 0;
    for (size_t i = 0; i < max_lights; i++) {
        if (lights[i].num_nbrs == 2) {
            start = i;
        }
    }
    size_t next = 0;
    size_t side_len = 1;
    bool visited[max_lights];
    visited[start] = true;
    while (lights[next].num_nbrs != 2) {
        for (size_t i = 0; i < lights[start].num_nbrs; i++) {
            size_t candidate = lights[start].nbrs[i];
            if (lights[candidate].num_nbrs <= 3 && !visited[candidate]) {
                visited[candidate] = true;
                start = candidate;
                next = start;
                side_len++;
                break;
            }
        }
    }
    return side_len;
}

static size_t **create_grid(size_t side_length)
{
    size_t **light_grid = (size_t **)calloc(side_length, sizeof(size_t *));
    if (light_grid == NULL) {
        perror("light_grid allocation failed.");
        return NULL;
    }
    for (size_t i = 0; i < side_length; i++) {
        light_grid[i] = (size_t *)calloc(side_length, sizeof(size_t));
        if (light_grid[i] == NULL) {
            for (size_t j = 0; j < i; j++) {
                free(light_grid[j]);
            }
            free(light_grid);
            perror("light_grid member allocation failed.");
            return NULL;
        }
    }

    return light_grid;
}

static void free_grid(size_t **grid, size_t side_length)
{
    for (size_t i = 0; i < side_length; i++) {
        free(grid[i]);
    }
    free(grid);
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

static void print_lights(Light *lights, size_t num_lights)
{
    for (size_t i = 0; i <= num_lights; i++) {
        printf("-- Light %zu --\nAlive: %d\nNumNbrs: %zu\nAliveNbrs: %zu\nNbrs: ",
                lights[i].id,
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

static size_t find_num_lights(Light *lights, size_t max_lights)
{
    size_t num_lights = 0;
    for (size_t i = 1; i <= max_lights; i++) {
        if (lights[i].alive) {
            num_lights++;
        }
    }
    return num_lights;
}

// call on a node when killing it, so that its neighbors
// get their count updated.
static void update_nbrs(Light *lights, size_t light)
{
    for (size_t n = 0; n < lights[light].num_nbrs; n++) {
        size_t neighbor = lights[light].nbrs[n];
        lights[neighbor].alive_nbrs--;
    }
}

static size_t abs_diff(size_t a, size_t b)
{
    return (a > b) ? (a - b) : (b - a);
}

static void apply_transform(int i, int j, int t, int max_idx, int *out_i, int *out_j)
{
    int ni = i;
    int nj = j;

    if (t & 1) {
        nj = max_idx - nj;
    }
    if (t & 2) {
        ni = max_idx - ni;
    }
    if (t & 4) {
        int tmp = ni;
        ni = nj;
        nj = tmp;
    }

    *out_i = ni;
    *out_j = nj;
}
static bool check_orientation(int i1, int i2, int i3, int j1, int j2, int j3)
{
    return 
       (i2 - i2 == -18 &&
        j2 - j1 == 29  &&
        i3 - i1 == 9   &&
        j3 - j1 == 5   &&
        i3 - i2 == 27  &&
        j3 - j2 == -24);
}

static bool check_manhattan(size_t i1, size_t i2, size_t j1, size_t j2)
{
    size_t dist = abs_diff(i1, i2) + abs_diff(j1, j2);
    return dist == 1;
}

static bool check_cell(size_t **light_grid, size_t i, size_t j, size_t grid_size)
{
    if (i < grid_size && j < grid_size && light_grid[i][j] == 0) {
        return true;
    } else {
        return false;
    }
}

#endif // DAY_6_H
