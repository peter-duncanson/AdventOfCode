#include <stdio.h>
#include <stdlib.h>

typedef struct {
    int rows;
    int cols;
} Gridsize;

typedef struct {
    int i;
    int j;
} Point;

void part_one(const char *puzzle_input, int rows, int cols);
void part_two(const char *puzzle_input, int rows, int cols);
Gridsize *find_grid_size(const char *puzzle_input);

const char *day_3 = "day_3.txt";

int main(void)
{
    // part_one(day_3);
    Gridsize *grid_size = find_grid_size(day_3);
    int rows = grid_size->rows;
    int cols = grid_size->cols;
    free(grid_size);

    part_one(day_3, rows, cols);

    return EXIT_SUCCESS;
}

void part_one(const char *puzzle_input, int rows, int cols)
{
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    int grid[rows][cols];
    int squares = 0;
    int candidates[cols];
    int candidates_idx = 0;
    int i = 0;
    int j = 0;
    int d = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        switch (c) {
            case '#':
                grid[i][j++] = 1;
                break;
            case '.':
                grid[i][j++] = 0;
                break;
            default:
                break;
        }
        if (j >= cols) {
            j = 0;
            i++;
        }
    }
    fclose(fp);
    
    // for each row
    for (i = 0; i < rows; i++) {
        // for each column
        for (j = 0; j < cols; j++) {
            // if the position is a tree
            if (grid[i][j] == 1) {
                // find the next trees
                for (d = 1; d < cols - j; d++) {
                    // if the position is a tree, it is a 
                    // candidate to make a square
                    if (grid[i][j + d]) {
                        // record the distance from the tree to the candidate
                        // to check later
                        candidates[candidates_idx++] = d;
                    }
                }
                // go through the candidates and check if they form a square
                for (int k = 0; k < candidates_idx; k++) {
                    int dx = candidates[k];
                    if ((i + dx) < rows &&
                        (j + dx) < cols &&
                        grid[i + dx][j] &&
                        grid[i + dx][j + dx]) {
                        squares++;
                    }
                }
                candidates_idx = 0;
            }
        }
    }

    printf("squares: %d\n", squares);
}


void part_two(const char *puzzle_input, int rows, int cols)
{ 
    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    int grid[rows][cols];
    int squares = 0;
    int candidates[cols];
    int candidates_idx = 0;
    int candidates_rot[cols];
    int candidates_rot_idx = 0;
    int i = 0;
    int j = 0;
    int d = 0;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        switch (c) {
            case '#':
                grid[i][j++] = 1;
                break;
            case '.':
                grid[i][j++] = 0;
                break;
            default:
                break;
        }
        if (j >= cols) {
            j = 0;
            i++;
        }
    }
    fclose(fp);
    
    // s0       s1
    //
    //
    // s4       s3
    // for this one, we can do much the same as before except that 
    // we also have to search for a second candidate for a rotated
    // square each iteration.
    // let the position of s0 = i, j.
    // we search the jth row from i + 1 to cols for s1.
    // let the position of s1 = j, j'
    // we now can find the position of s2,
    // let the position of s2 = j', j' - j
    // we can now find the position of s3,
    // let the position of s3 = j' - j, i
    // so in the end we end up with a set of 4 numbers,
    // i, j, j' (the j position of s1) and j' - j (the j postion of s2 and i position of s3)
    // for each row
    for (i = 0; i < rows; i++) {
        // for each column
        for (j = 0; j < cols; j++) {
            // if the position is a tree
            if (grid[i][j] == 1) {
                // find the next trees
                for (d = 1; d < cols - j; d++) {
                    // if the position is a tree, it is a 
                    // candidate to make a square
                    if (grid[i][j + d]) {
                        // record the distance from the tree to the candidate
                        // to check later
                        candidates[candidates_idx++] = d;
                    }
                }
                // search for candidates for a rotated tree
                for (int a = i + 1; a < cols; a++) {
                    if (grid[j][a] == 1) {

                    }
                }
                // go through the candidates and check if they form a square
                for (int k = 0; k < candidates_idx; k++) {
                    int dx = candidates[k];
                    if ((i + dx) < rows &&
                        (j + dx) < cols &&
                        grid[i + dx][j] &&
                        grid[i + dx][j + dx]) {
                        squares++;
                    }
                }
                candidates_idx = 0;
            }
        }
    }

    printf("squares: %d\n", squares);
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
