#include <stdio.h>
#include <stdlib.h>
#include "day_4.h"

// const char *puzzle_input = "test/test_1.txt";
const char *puzzle_input = "day_4.txt";

int main(void)
{
    size_t lines;

    Barcode **barcodes = get_barcode_array(puzzle_input, &lines);
    size_t part_one_sol = part_one(barcodes, lines);
    printf("Part 1: %zu\n", part_one_sol);
    free_barcode_array(barcodes, lines);

    size_t count = remove_newlines(puzzle_input, "part2.txt");
    int *barcode = get_one_barcode_array("part2.txt", count);
    size_t part_two_sol = scan_line(barcode, count, 1);
    printf("Part 2: %zu\n", part_two_sol);
    free(barcode);

    return EXIT_SUCCESS;
}
