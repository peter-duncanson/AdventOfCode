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

size_t count[6] = { 0 };

int main(void)
{
    part_one();
    part_two();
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
    printf("Part 1: %ld\n", total_distance);

    fclose(fp);
}

void part_two(void)
{
    FILE *fp = fopen("day_2.txt", "r");
    if (fp == NULL) exit(EXIT_FAILURE);
    int c = fgetc(fp);
    fclose(fp);
    // TODO
    size_t max_distance = 0;
    for (int i = RED; i <= VIOLET; i++) {
        if ((count[i] != 0) && (i != VIOLET)) {
            max_distance += (count[i] * 6);
            max_distance += 5;
        } else continue;
    }
    printf("Part 2: %ld\n", max_distance);
}
