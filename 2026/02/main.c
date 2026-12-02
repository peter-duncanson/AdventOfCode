#include <stdio.h>
#include <stdlib.h>

typedef enum {
    RED,
    ORANGE,
    YELLOW,
    GREEN,
    BLUE,
    VIOLET
} Waypoint;

void part_one(const char *input_file, Waypoint start_location);
void part_two(void);

int count[6] = { 0 };

int main(void)
{
    part_one("day_2.txt", RED);
    part_two();
    return EXIT_SUCCESS;
}

void part_one(const char *input_file, Waypoint start_location)
{
    FILE *fp = fopen(input_file, "r");
    if (fp == NULL) exit(EXIT_FAILURE);

    int next_position;
    int position_idx = start_location;
    int next_position_idx;
    int dx;
    int total_distance = 0;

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
    printf("Part 1: %d\n", total_distance);
    fclose(fp);
}

void part_two(void)
{
    // initialize as the amount from stepping backwards through the
    // waypoints once, assuming we have all of them
    // missing waypoints will be compensated for by subtracting 6 when
    // count[i] = 0
    int max_distance = 31;

    for (int i = VIOLET; i >= RED; i--) {
        max_distance += ((count[i] - 1) * 6);
    } 
    printf("Part 2: %d\n", max_distance);
}
