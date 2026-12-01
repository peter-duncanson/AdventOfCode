#include <stdio.h>
#include <stdlib.h>

#define ARR_SIZE 1000

void day_one(void);

int main(void)
{
    day_one();
    return EXIT_SUCCESS;
}

// Find the product of the three most common (part 1) and least common (part 2)
// numbers in the input
typedef struct {
    size_t number;
    size_t amount;
} Number;

int compare(const void *a, const void *b)
{
    const Number *p_a = (const Number *)a;
    const Number *p_b = (const Number *)b;
    if (p_a->amount < p_b->amount) {
        return -1;
    } else if (p_a->amount > p_b->amount) {
        return 1;
    } else {
        return 0;
    }
}

void day_one(void)
{
    FILE *fp = fopen("part_1.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(EXIT_FAILURE);
    }
    
    Number *numbers = calloc(ARR_SIZE, sizeof(Number));
    char buffer[5];
    size_t solution_1 = 1;
    size_t solution_2 = 1;
    size_t n;

    while (fgets(buffer, 5, fp)) {
        n = strtol(buffer, NULL, 10);
        numbers[n].number = n;
        numbers[n].amount++;
    }

    qsort(numbers, ARR_SIZE, sizeof(Number), &compare);
    // The last 3 elememts of numbers array now hold the most common numbers 
    for (size_t i = ARR_SIZE - 3; i < ARR_SIZE; i++) {
        solution_1 *= numbers[i].number;
    }

    // The first 3 elements that are not zero are the least common
    Number *find_nonzero = numbers;
    while (find_nonzero->amount == 0) {
        find_nonzero++;
    }
    for (Number *p = find_nonzero; p < find_nonzero + 3; p++) {
        solution_2 *= p->number;
    }

    printf("Part 1 solution = %ld\n", solution_1);
    printf("Part 2 solution = %ld\n", solution_2);

    free(numbers);
    fclose(fp);
}
