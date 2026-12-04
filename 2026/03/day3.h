#ifndef _DAY_3_H
#define _DAY_3_H
#include <stdio.h>
#include <stdlib.h>

typedef struct {
    size_t i;
    size_t j;
    size_t di;
    size_t dj;
} Node;

void part_one(size_t rows, size_t cols, size_t **grid);
void part_two(size_t rows, size_t cols, size_t **grid);

#endif
