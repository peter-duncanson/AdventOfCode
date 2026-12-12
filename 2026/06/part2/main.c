#include "queue.h"
#include "day_6.h"

int main(void)
{
    // const char *input_file = "day6.txt";
    const char *input_file = "test.txt";

    size_t **lines = parse_input(input_file);
    size_t max_lights = find_largest_num(lines);
    Light lights[max_lights + 1];

    init_lights_array(lights, max_lights);
    set_lights_array(lights, lines, max_lights);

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
    int test_i = 0;
    int test_j = 0;

    int i1 = light[1].i;
    int i2 = light[2].i;
    int i3 = light[3].i;
    int j1 = light[1].j;
    int j2 = light[2].j;
    int j3 = light[3].j;

    for (int i = 0; i < 7; i++) {
        apply_transform()
    }


    queue_free(q);
    free_grid(light_grid, side_length);
    free_input_array(lines);
    return EXIT_SUCCESS;
}






    // size_t next = 0;
    // size_t side_len = 1;
    // bool visited[max_lights];
    // visited[start] = true;
    // while (lights[next].num_nbrs != 2) {
    //     for (size_t i = 0; i < lights[start].num_nbrs; i++) {
    //         size_t candidate = lights[start].nbrs[i];
    //         // printf("candidate: %zu\n", candidate);
    //         if (lights[candidate].num_nbrs <= 3 && !visited[candidate]) {
    //             // printf("visited %zu\n", candidate);
    //             visited[candidate] = true;
    //             start = candidate;
    //             next = start;
    //             side_len++;
    //             break;
    //         }
    //     }
    // }
    // printf("side_len = %zu\n", side_len);
    //
    // for (size_t i = 0; i < side_length; i++) {
    //     for (size_t j = 0; j < side_length; j++) {
    //         printf("%4zu ", light_grid[i][j]);
    //     } puts("");
    // }
    // puts("");
    // for (size_t i = 0; i < side_length; i++) {
    //     for (size_t j = 0; j < side_length; j++) {
    //         printf("%4zu ", light_grid[j][i]);
    //     } puts("");
    // }
    //
    // puts("");
    // for (ssize_t i = side_length - 1; i >= 0; i--) {
    //     for (ssize_t j = side_length - 1; j >= 0; j--) {
    //         printf("%4zu ", light_grid[j][i]);
    //     } puts("");
    // }
    // puts("");
    // for (ssize_t i = side_length - 1; i >= 0; i--) {
    //     for (ssize_t j = side_length - 1; j >= 0; j--) {
    //         printf("%4zu ", light_grid[i][j]);
    //     } puts("");
    // }
    // puts("");
    //
    // for (ssize_t i = side_length - 1; i >= 0; i--) {
    //     for (ssize_t j = 0; j < side_length; j++) {
    //         printf("%4zu ", light_grid[i][j]);
    //     } puts("");
    // }
    // puts("");
    // for (ssize_t i = side_length - 1; i >= 0; i--) {
    //     for (ssize_t j = 0; j < side_length; j++) {
    //         printf("%4zu ", light_grid[j][i]);
    //     } puts("");
    // }
    // puts("");
    // for (ssize_t i = 0; i < side_length; i++) {
    //     for (ssize_t j = side_length - 1; j >= 0; j--) {
    //         printf("%4zu ", light_grid[i][j]);
    //     } puts("");
    // }
    // puts("");
    // for (ssize_t i = 0; i < side_length; i++) {
    //     for (ssize_t j = side_length - 1; j >= 0; j--) {
    //         printf("%4zu ", light_grid[j][i]);
    //     } puts("");
    // }
    // puts("");
    // int i1 = lights[1].i;
    // int i2 = lights[2].i;
    // int i3 = lights[3].i;
    // int j1 = lights[1].j;
    // int j2 = lights[2].j;
    // int j3 = lights[3].j;

    // int i1 = lights[1].i;
    // int i2 = lights[2].i;
    // int i3 = lights[3].i;
    // int j1 = side_length - lights[1].j;
    // int j2 = side_length - lights[2].j;
    // int j3 = side_length - lights[3].j;
    
    // int i1 = lights[1].j;
    // int i2 = lights[2].j;
    // int i3 = lights[3].j;
    // int j1 = lights[1].i;
    // int j2 = lights[2].i;
    // int j3 = lights[3].i;

    // int i1 = lights[1].j;
    // int i2 = lights[2].j;
    // int i3 = lights[3].j;
    // int j1 = side_length - lights[1].i;
    // int j2 = side_length - lights[2].i;
    // int j3 = side_length - lights[3].i;

    // int i1 = side_length - lights[1].i;
    // int i2 = side_length - lights[2].i;
    // int i3 = side_length - lights[3].i;
    // int j1 = lights[1].j;
    // int j2 = lights[2].j;
    // int j3 = lights[3].j;
    
    // int i1 = side_length - lights[1].i;
    // int i2 = side_length - lights[2].i;
    // int i3 = side_length - lights[3].i;
    // int j1 = side_length - lights[1].j;
    // int j2 = side_length - lights[2].j;
    // int j3 = side_length - lights[3].j;

    // int i1 = side_length - lights[1].j;
    // int i2 = side_length - lights[2].j;
    // int i3 = side_length - lights[3].j;
    // int j1 = lights[1].i;
    // int j2 = lights[2].i;
    // int j3 = lights[3].i;

    // int i1 = side_length - lights[1].j;
    // int i2 = side_length - lights[2].j;
    // int i3 = side_length - lights[3].j;
    // int j1 = side_length - lights[1].i;
    // int j2 = side_length - lights[2].i;
    // int j3 = side_length - lights[3].i;
