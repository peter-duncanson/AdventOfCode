#include "day_6.h"

int main(void)
{
    // const char *input_file = "day6.txt";
    const char *input_file = "test.txt";

    size_t **lines = parse_input(input_file);
    size_t num_lights = find_largest_num(lines);

    Node lights[num_lights + 1];

    bool dead[num_lights + 1];
    for (size_t i = 0; i < num_lights; i++) {
        dead[i] = true;
    }

    for (size_t i = 0; i <= num_lights; i++) {
        lights[i].value = i;
        lights[i].num_nbrs = 0;
    }

    for (size_t i = 0; i < line_count; i++) {
        size_t r = lines[i][1];
        dead[r] = false;
        for (size_t j = 2; j <= lines[i][0]; j++) {
            size_t l = lines[i][j];
            lights[r].nbrs[lights[r].num_nbrs++] = l;
            lights[l].nbrs[lights[l].num_nbrs++] = r;
            dead[l] = false;
        }
    }
    
    size_t s = 0;
    for (size_t i = 1; i <= num_lights; i++) {
        if (lights[i].num_nbrs == 2) {
            s = i;
            break;
        }
    }

    while (1) {
        
        for (size_t i = 0; i < lights[s].num_nbrs; i++) {
            if (lights[s].nbrs[i] < 4) {
                dead[lights[s]] = true;
                s = lights[s].nbrs[i];

            }
        }
    }



    free_input_array(lines);
    return EXIT_SUCCESS;
}

// size_t find_center(size_t )

    // for (size_t i = 0; i < lights[0].num_nbrs; i++) {
    //     printf("%zu\n", lights[0].nbrs[i]);
    // }
    // for (size_t i = 0; i <= num_lights; i++) {
    //     printf("Light: %zu\nNbrs: %zu\n", lights[i].value, lights[i].num_nbrs);
    //     for (size_t j = 0; j < lights[i].num_nbrs; j++) {
    //         printf("%zu\n", lights[i].nbrs[j]);
    //     }
    //     puts("----------------------------------------");
    // }
    //

    // print_input(lines);
    
