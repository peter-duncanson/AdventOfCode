#include "day_4.h"

Barcode **get_barcode_array(const char *puzzle_input, size_t *lines)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        perror("Function array_from_input() failed to open file");
        exit(EXIT_FAILURE);
    }

    *lines = 0;
    int c;
    int last_char = '\n';
    while ((c = fgetc(fp)) != EOF) {
        if (c == '\n') {
            *lines += 1;
        }
        last_char = c;
    }
    if (last_char != '\n') {
        *lines += 1;
    }

    if (*lines == 0) {
        fclose(fp);
        return NULL;
    }

    Barcode **barcode_array = malloc(*lines * sizeof(Barcode *));
    if (barcode_array == NULL) {
        perror("malloc failed allocating barcode_array");
        fclose(fp);
        exit(EXIT_FAILURE);
    }

    rewind(fp);

    for (size_t i = 0; i < *lines; i++) {
        barcode_array[i] = malloc(sizeof(Barcode));
        if (barcode_array[i] == NULL) {
            perror("malloc failed allowcaing barcode element");
            fclose(fp);
            exit(EXIT_FAILURE);
        }

        long line_start = ftell(fp);
        size_t code_len = 0;

        while ((c = fgetc(fp)) != '\n' && c != EOF) {
            code_len++;
        }

        barcode_array[i]->len = code_len;
        barcode_array[i]->code = malloc(code_len * sizeof(int));
        if (barcode_array[i]->code == NULL && code_len > 0) {
            perror("malloc failed allocating code array");
            fclose(fp);
            exit(EXIT_FAILURE);
        }

        fseek(fp, line_start, SEEK_SET);
        for (size_t code_idx = 0; code_idx < code_len; code_idx++) {
            barcode_array[i]->code[code_idx] = fgetc(fp);
        }

        if (c == '\n') fgetc(fp);
    } fclose(fp);
    return barcode_array;
}

size_t part_one(Barcode **barcode_array, size_t lines)
{
    size_t instructions = 0;

    for (size_t i = 0; i < lines; i++) {
        instructions += scan_line(barcode_array[i]->code, barcode_array[i]->len, 1);
    }

    return instructions;
}

size_t scan_line(int *line, size_t line_len, size_t pattern_len)
{
    int pattern_buffer[pattern_len];
    memcpy(pattern_buffer, line, pattern_len * sizeof(int));
    for (size_t i = 0; i < line_len; i++) {
        size_t check = i % pattern_len;
        if (line[i] == pattern_buffer[check] || line[i] == '?') {
            continue;
        } else if (pattern_buffer[check] == '?') {
            pattern_buffer[check] = line[i];
        } else {
            return scan_line(line, line_len, pattern_len + 1);
        }
    }
    return pattern_len;
}

void free_barcode_array(Barcode **barcode_array, size_t lines)
{
    for (size_t i = 0; i < lines; i++) {
        free(barcode_array[i]->code);
        free(barcode_array[i]);
    }
    free(barcode_array);
}

size_t remove_newlines(const char *input_file, const char *output_file)
{
    FILE *fp_in = fopen(input_file, "r");
    if (fp_in == NULL) {
        perror("Function remove_newlines() failed to open file");
        exit(EXIT_FAILURE);
    }
    FILE *fp_out = fopen(output_file, "w");
    if (fp_out == NULL) {
        perror("Function remove_newlines() failed to open file");
        exit(EXIT_FAILURE);
    }

    size_t count = 0;
    int c;

    while ((c = fgetc(fp_in)) != EOF) {
        if (c != '\n') {
            count++;
            fputc(c, fp_out);
        }
    }

    fclose(fp_in);
    fclose(fp_out);
    return count;
}

int *get_one_barcode_array(const char *input_file, size_t count)
{
    int *one_barcode_array = malloc(count * sizeof(int));
    if (one_barcode_array == NULL) {
        perror("malloc failed in function get_one_barcode_array()");
        exit(EXIT_FAILURE);
    }
    int *p = one_barcode_array;

    FILE *fp = fopen(input_file, "r");
    if (fp == NULL) {
        perror("Function get_one_barcode_array() failed to open file");
        exit(EXIT_FAILURE);
    }

    int c;

    while ((c = fgetc(fp)) != EOF) {
        *p++ = c;
    }

    return one_barcode_array;
}
