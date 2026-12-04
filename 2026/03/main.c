#include "day3.h"

int main(void)
{
    const char *puzzle_input = "day_3.txt";


    FILE *fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    size_t rows = 0, i;
    size_t cols = 0, j;
    int c;

    while ((c = fgetc(fp)) != EOF) {
        if ((rows == 0) && (c != '\n')) cols++;
        if (c == '\n') rows++;
    } fclose(fp);

    printf("rows: %zu\ncols: %zu\n", rows, cols);

    size_t **grid = malloc(rows * sizeof(size_t *));
    if (grid == NULL) {
        printf("malloc failed for grid.\n");
        exit(EXIT_FAILURE);
    }
    for (i = 0; i < rows; i++) {
        grid[i] = malloc(cols * sizeof(size_t));
        if (grid[i] == NULL) {
            printf("malloc failed for grid[%zu].\n", i);
            exit(EXIT_FAILURE);
        }
    }

    fp = fopen(puzzle_input, "r");
    if (fp == NULL) {
        printf("Error opening file.\n");
        exit(EXIT_FAILURE);
    }

    i = 0;
    j = 0;
    while ((c = fgetc(fp)) != EOF) {
        if (c == '#') {
            grid[i][j++] = 1;
        } else if (c == '.'){
            grid[i][j++] = 0;
        } else {
            j = 0;
            i++;
        }
    } fclose(fp);

    part_one(rows, cols, grid);
    part_two(rows, cols, grid);

    for (i = 0; i < rows; i++) {
        free(grid[i]);
    } free(grid);

    return EXIT_SUCCESS;
}

void part_one(size_t rows, size_t cols, size_t **grid)
{
    size_t candidates[cols];
    size_t candidates_idx = 0;
    size_t i = 0;
    size_t j = 0;
    size_t d = 0;
    size_t squares = 0;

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
                for (size_t k = 0; k < candidates_idx; k++) {
                    size_t dx = candidates[k];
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

    printf("Part one squares: %zu\n", squares);
}

void part_two(size_t rows, size_t cols, size_t **grid)
{
    Node possible;
    size_t squares = 0;
    // for each row besides the last one
    for (size_t i = 0; i < rows - 1; i++) {
        // for each element in those rows besides the last one
        for (size_t j = 0; j < cols - 1; j++) {
            // if that element is 1 and not 0
            // check s0
            if (grid[i][j]) {
                // for each row from i to total rows
                for (size_t s_i = i; s_i < rows; s_i++) {
                    // for each element in those rows at least one position
                    // forward from original
                    for (size_t s_j = j + 1; s_j < cols; s_j++) {
                        // if this element is 1 and not zero, it may form a square
                        // check s1
                        if (grid[s_i][s_j]) {
                            // record the position of this possible second vertex
                            possible.i = s_i;
                            possible.j = s_j;
                            possible.di = s_i - i;
                            possible.dj = s_j - j;
                            // if the next position in the square is a valid grid location
                            if ((s_i + possible.dj) < rows && (s_j - possible.di) < cols) {
                                // if this valid grid location is 1 and not zero
                                possible.i += possible.dj;
                                possible.j -= possible.di;
                            } else continue;
                            // check s2
                            if (grid[possible.i][possible.j]) {
                                // if the next position in the square is a valid position
                                // set move the node to this next position
                                possible.i -= possible.di;
                                possible.j -= possible.dj;
                                // if the next node is a valid position
                                // if the last location in the grid is 1 and not zero, we 
                                // found a square
                            } else continue;


                            if (possible.i < rows && possible.j < cols) {
                            } else continue;

                            if (grid[possible.i][possible.j]) {
                                printf("i = %zu j = %zu\n", possible.i, possible.j);
                                squares++;
                            }
                        }
                    }
                }
            }
        }
    }
    printf("Part 2: %zu\n", squares);
}
