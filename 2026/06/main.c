#include "day_6.h"

int main(void)
{
    const char *input_file = "day6.txt";
    // const char *input_file = "test.txt";

    size_t **lines = parse_input(input_file);
    size_t num_lights = find_largest_num(lines);
    Node lights[num_lights + 1];
    bool to_die[num_lights + 1];

    for (size_t i = 0; i <= num_lights; i++) {
        lights[i].value = i;
        lights[i].num_nbrs = 0;
        lights[i].alive_nbrs = 0;
        lights[i].alive = false;
        to_die[i] = false;
    }

    for (size_t i = 0; i < line_count; i++) {
        size_t r = lines[i][1];
        lights[r].alive = true;
        for (size_t j = 2; j <= lines[i][0]; j++) {
            size_t l = lines[i][j];
            lights[r].nbrs[lights[r].num_nbrs++] = l;
            lights[r].alive_nbrs++;
            lights[l].nbrs[lights[l].num_nbrs++] = r;
            lights[l].alive_nbrs++;
            lights[l].alive = true;
        }
    }
    size_t num_alive = 0;
    for (size_t i = 0; i <= num_lights; i++) {
        if (lights[i].alive) {
            num_alive++;
        }
    }

    bool done = false;
    while (!done) {
        done = true;
        for (size_t i = 0; i <= num_lights; i++) {
            if (lights[i].alive && lights[i].alive_nbrs <= 3) {
                to_die[i] = true;
                done = false;
            }
        }

        for (size_t i = 0; i <= num_lights; i++) {
            if (to_die[i]) {
                lights[i].alive = false;
                update_nbrs(lights, i);
                to_die[i] = false;
                num_alive--;
                if (num_alive == 1) {
                    done = true;
                    break;
                }
            }
        }
    }

    for (size_t i = 0; i <= num_lights; i++) {
        if (lights[i].alive) {
            printf("%zu\n", lights[i].value);
        }
    }


    free_input_array(lines);
    return EXIT_SUCCESS;
}
