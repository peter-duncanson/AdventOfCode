#include <stdio.h>
#include <stdlib.h>

#define PART_ONE_ARR_SIZE 1000

void part_1(void);

int main(void)
{
    part_1();
    return EXIT_SUCCESS;
}

// Find the product of the three most common numbers in the input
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

void part_1(void)
{
    FILE *fp = fopen("part_1.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(EXIT_FAILURE);
    }
    
    Number *numbers = calloc(PART_ONE_ARR_SIZE, sizeof(Number));
    char buffer[5];
    size_t solution = 1;
    size_t n;

    while (fgets(buffer, 5, fp)) {
        n = strtol(buffer, NULL, 10);
        numbers[n].number = n;
        numbers[n].amount++;
    }

    qsort(numbers, PART_ONE_ARR_SIZE, sizeof(Number), &compare);
    // The last 3 elememts of numbers array now hold the most common numbers 
    for (size_t i = PART_ONE_ARR_SIZE - 3; i < PART_ONE_ARR_SIZE; i++) {
        solution *= numbers[i].number;
    }
    printf("Solution = %ld\n", solution);

    free(numbers);
    fclose(fp);
}
