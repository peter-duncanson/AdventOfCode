#ifndef _DAY_4_H
#define _DAY_4_H
#include <stdio.h>
#include <stdlib.h>
#include <stdbool.h>
#include <string.h>

typedef struct {
    int *code;
    size_t len;
} Barcode;

Barcode **get_barcode_array(const char *puzzle_input, size_t *lines);
size_t part_one(Barcode **barcode_array, size_t lines);
size_t scan_line(int *line, size_t line_len, size_t pattern_len);
void free_barcode_array(Barcode **barcode_array, size_t lines);


size_t remove_newlines(const char *input_file, const char *output_file);
int *get_one_barcode_array(const char *input_file, size_t count);

#endif
