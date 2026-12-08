#include "day_5.h"

int main(void)
{
    // const char *puzzle_input = "test/test_1.txt";
    const char *puzzle_input = "day_5.txt";
    size_t op_count = 0;
    size_t value = 0;
    size_t k = 3;       // length of permutations
    size_t n = 0;


    Button *button_array = get_buttons(puzzle_input, &op_count);
    size_t **permutations = get_permutes(op_count, k, &n);

    part_one(permutations, button_array, n, k, &value);

    printf("Part 1: %zu\n", value);

    free_button_array(button_array);
    free_permutations(permutations, n);

    return EXIT_SUCCESS;
}
