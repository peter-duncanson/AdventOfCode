#include <stdio.h>
#include <stdlib.h>

// grid of # (tree) and . (ground)
// count the number of times that four trees occur exactly at the four corners
// of a grid aligned square.
typedef struct {
    int rows;
    int cols;
} Gridsize;

int part_one(const char *puzzle_input, int rows, int cols);
Gridsize *find_grid_size(const char *puzzle_input);

const char *day_3 = "day_3.txt";

int main(void)
{
    // part_one(day_3);
    Gridsize *grid_size = find_grid_size("day_3.txt");
    int rows = grid_size->rows;
    int cols = grid_size->cols;
    free(grid_size);

    // printf("rows: %d\ncols: %d\n", grid_size->rows, grid_size->cols);
    return EXIT_SUCCESS;
}

int part_one(const char *puzzle_input, int rows, int cols)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    int grid[rows][cols];

    

    return 0;    
}

Gridsize *find_grid_size(const char *puzzle_input)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    int rows = 0;
    int cols = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        if ((rows == 0) && (c != '\n')) cols++;
        if (c == '\n') rows++;
    }
    Gridsize *grid_size = malloc(sizeof(Gridsize));
    grid_size->rows = rows;
    grid_size->cols = cols;
    fclose(fp);
    return grid_size;
}
