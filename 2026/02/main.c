#include <stdio.h>
#include <stdlib.h>

void part_one(void);
void part_two(void);

enum color_positions {
    RED,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET
};

int main(void)
{
    part_one();
    return EXIT_SUCCESS;
}

void part_one(void)
{
    FILE *fp = fopen("day_2.txt", "r");
    if (fp == NULL) exit(EXIT_FAILURE);

    int next_position;
    int position_idx = RED;
    int next_position_idx;
    int dx;
    size_t total_distance = 0;

    size_t count[6] = { 0 };
        
    while ((next_position = fgetc(fp)) != '\n') {
        switch (next_position) {
            case 'r':
                next_position_idx = RED;
                count[RED]++;
                break;
            case 'o':
                next_position_idx = ORANGE;
                count[ORANGE]++;
                break;
            case 'y':
                next_position_idx = YELLOW;
                count[YELLOW]++;
                break;
            case 'g':
                next_position_idx = GREEN;
                count[GREEN]++;
                break;
            case 'b':
                next_position_idx = BLUE;
                count[BLUE]++;
                break;
            case 'v':
                next_position_idx = VIOLET;
                count[VIOLET]++;
                break;
        }

        if (position_idx > next_position_idx) {
            dx = 6 - (position_idx - next_position_idx);
        } else if (position_idx < next_position_idx) {
            dx = next_position_idx - position_idx;
        } else {
            dx = 6;
        }

        position_idx = next_position_idx;
        total_distance += dx;
    }
    printf("%ld\n", total_distance);

    for (size_t i = RED; i <= VIOLET; i++) {
        printf("i = %ld count = %ld\n", i, count[i]);
    }
    fclose(fp);
}

// void part_two(void)
// {
//     FILE *fp = fopen("day_2.txt", "r");
//     if (fp == NULL) exit(EXIT_FAILURE);
//
//     size_t count[6] = { 0 };
//     int c;
//
//     while ((c = fgetc(fp)) != '\n') {
//
//     }
//
// }
