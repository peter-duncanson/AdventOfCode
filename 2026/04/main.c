#include <stdio.h>
#include <stdlib.h>
#include "day_4.h"

size_t part_one(const char *puzzle_input);

const char *puzzle_input = "test_1.txt";
// const char *puzzle_input = "day_4.txt";

int main(void)
{
    part_one(puzzle_input);
    return EXIT_SUCCESS;
}

size_t part_one(const char *puzzle_input)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        perror("File failed to open in function part_one()");
        exit(EXIT_FAILURE);
    }

    size_t instructions = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        puts("");
    }
}
