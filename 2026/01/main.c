#include <stdio.h>
#include <stdlib.h>

int part_1(void);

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

int part_1(void)
{
    FILE *fp = fopen("part_1.txt", "r");
    if (fp == NULL) {
        printf("Error opening file\n");
        exit(EXIT_FAILURE);
    }

    Number *numbers = calloc(1000, sizeof(Number));
    char buffer[5];
    size_t solution = 1;
    size_t n;

    while (fgets(buffer, 5, fp)) {
        n = strtol(buffer, NULL, 10);
        numbers[n].number = n;
        numbers[n].amount++;
    }

    qsort(numbers, 1000, sizeof(Number), &compare);
    
    for (size_t i = 997; i < 1000; i++) {
        solution *= numbers[i].number;
    }
    printf("Solution = %ld\n", solution);
    free(numbers);
    fclose(fp);
    return solution;
}
