#include "queue.h"
#include "day_6.h"

int main(void)
{
    const char *input_file = "day6.txt";
    // const char *input_file = "test.txt";

    size_t **lines = parse_input(input_file);
    size_t max_lights = find_largest_num(lines);
    Light lights[max_lights + 1];

    init_lights_array(lights, max_lights);
    set_lights_array(lights, lines, line_count);

    size_t side_length = get_side_length(lights, max_lights);
    size_t **light_grid = create_grid(side_length);
    
    size_t start_point = find_start(lights, max_lights);
    light_grid[0][0] = start_point;
    lights[start_point].i = 0;
    lights[start_point].j = 0;
    lights[start_point].alive = false;

    size_t check_i;
    size_t check_j;
    ssize_t di[] = { -1, 0, 1, 0 };
    ssize_t dj[] = { 0, 1, 0, -1 };

    Queue *q = queue_create();
    queue_status = queue_push(q, start_point);
    while (queue_size(q) != 0) {
        // pop current
        size_t curr = queue_pop(q, &queue_status);
        if (queue_status) {
            // for each of the neighbor l of curr (the already placed light)
            for (size_t c_ngbr = 0; c_ngbr < lights[curr].num_nbrs; c_ngbr++) {
                size_t l = lights[curr].nbrs[c_ngbr];
                if (!lights[l].alive) {
                    continue;
                }
                // try each of the cells around current
                // (-1, 0) (0, 1) (1, 0) (0, -1)
                // l must go somewhere here
                for (size_t k = 0; k < 4; k++) {
                    check_i = lights[curr].i + di[k];
                    check_j = lights[curr].j + dj[k];

                    // check that (i, j) of the cell is in bounds and not
                    // already occupied
                    if (!check_cell(light_grid, check_i, check_j, side_length)) {
                        continue;
                    } else {
                        // loop over neighbors of l
                        bool valid = true;
                        for (size_t l_i = 0; l_i < lights[l].num_nbrs; l_i++) {
                            size_t l_ngbr = lights[l].nbrs[l_i];
                            if (!lights[l_ngbr].placed) {
                                continue;
                            }
                            size_t l_ngbr_i = lights[l_ngbr].i;
                            size_t l_ngbr_j = lights[l_ngbr].j;

                            // if a neighbor is already placed,
                            if (light_grid[l_ngbr_i][l_ngbr_j] != 0) {
                                // confirm that manhattan distance with candidate cell
                                if (check_manhattan(l_ngbr_i, check_i, l_ngbr_j, check_j)) {
                                    valid = true;
                                } else {
                                    valid = false;
                                    break;
                                }
                            }
                        }
                        // if all already placed neighbors of l agrge
                        if (valid) {
                            // assign l to the candidate cell
                            light_grid[check_i][check_j] = l;
                            lights[l].placed = true;
                            // mark l dead
                            lights[l].alive = false;
                            // set position in l
                            lights[l].i = check_i;
                            lights[l].j = check_j;
                            // push l to queue
                            queue_push(q, l);
                            break;
                        }
                    }
                }
            }
        }
    }
    
    // try each rotation
    // apply_transform modified the test variables according to the
    // parameter t
    // we need to run apply_transform on the coordinates of points 1, 2, 3
    // for each possible transform parameter t { 0 .. 7 }
    // then we plug them into check_orientation to find out of this rotation is correct

    // allocate an array for the results of the rotations to live
    int correct_transform = -1;
    const int num_rots = 8;
    const int num_pts = 3;
    Point **points = malloc(sizeof(Point *) * num_rots);
    if (points == NULL) {
        perror("Failed allocating points");
        exit(EXIT_FAILURE);
    }
    for (int i = 0; i < num_rots; i++) {
        points[i] = malloc(sizeof(Point) * num_pts);
        if (points[i] == NULL) {
            for (int j = 0; j <= i; j++) {
                free(points[j]);
                free(points);
                perror("Failed allocating points array member");
                exit(EXIT_FAILURE);
            }
        }
    }

    Point *correct_points = malloc(sizeof(Point) * num_pts);
    correct_points[0].id = 1;
    correct_points[0].i = 47;
    correct_points[0].j = 30;
    correct_points[1].id = 2;
    correct_points[1].i = 29;
    correct_points[1].j = 59;
    correct_points[2].id = 3;
    correct_points[2].i = 56;
    correct_points[2].j = 35;

    // populate the array with the results
    for (int k = 0; k < 8; k++) {
        for (int n = 1; n <= 3; n++) {
            int test_i = 0;
            int test_j = 0;
            apply_transform(lights[n].i, lights[n].j, k, side_length - 1, &test_i, &test_j);
            points[k][n - 1].id = lights[n].id;
            points[k][n - 1].i = test_i;
            points[k][n - 1].j = test_j;
        }
        for (int n = 0; n < 3; n++) {

        }
    }
    int shift_i = 0;
    int shift_j = 0;

    for (int k = 0; k < num_rots; k++) {
        int cand_shift_i = correct_points[0].i - points[k][0].i;
        int cand_shift_j = correct_points[0].j - points[k][0].j;
        bool all_match = true;

        for (int n = 1; n < num_pts; n++) {
            int shifted_i = points[k][n].i + cand_shift_i;
            int shifted_j = points[k][n].j + cand_shift_j;

            if (shifted_i != correct_points[n].i || shifted_j != correct_points[n].j) {
                all_match = false;
                break;
            }
        }

        if (all_match) {
            correct_transform = k;
            shift_i = cand_shift_i;
            shift_j = cand_shift_j;
            break;
        }
    }

    if (correct_transform != -1) {
        int rot_2026_i = 0;
        int rot_2026_j = 0;
        apply_transform(lights[2026].i, lights[2026].j, correct_transform,
                        (int)side_length - 1, &rot_2026_i, &rot_2026_j);

        int final_2026_i = rot_2026_i + shift_i;
        int final_2026_j = rot_2026_j + shift_j;
        printf("2026: (%d, %d)\n", final_2026_i, final_2026_j);
    }
    for (int i = 0; i < num_rots; i++) {
        free(points[i]);
    } free(points);
    free(correct_points);
    
    queue_free(q);
    free_grid(light_grid, side_length);
    free_input_array(lines);
    return EXIT_SUCCESS;
}
