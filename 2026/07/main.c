#include "day_7.h"
#include "stack.h"
#include "hashmap.h"

int main(void)
{
    HashMap *lm = hash_map_new();
    Stack *s = stack_new();
    FILE *fp = fopen("test.txt", "r");
    size_t line_count = count_lines(fp);
    Location locs[line_count];
    

    // OPEN THE FILE AND PARSE
    // buffer to hold the current line
    char line_buffer[80];
    // index to know where to place the next location in the location array
    size_t count = 0;

    // go through the file line by line
    while (fgets(line_buffer, sizeof(line_buffer), fp)) {
        // take the first word, this is the ID of the location
        char *id = strtok(line_buffer, " ");
        // the rest of the line is important info
        char *data = strtok(NULL, "\n");

        // add the ID to the hash map along with is index in the array
        lm->add(lm, id, count);

        // determine if this location is known, midpoint, or offset
        if (strstr(data, "at")) {
            // the data will be at the end as x,y
            locs[count].status = KNOWN;
            data += 6;
            locs[count].data = malloc(strlen(data));
            memcpy(locs[count].data, data, strlen(data));
            locs[count].id = malloc(strlen(id));
            memcpy(locs[count].id, id, strlen(id));

        } else if (strstr(data, "between")) {
            // the data will be at the 
            locs[count].status = MIDPOINT;
            data += 11;
            locs[count].data = malloc(strlen(data));
            memcpy(locs[count].data, data, strlen(data));
            locs[count].id = malloc(strlen(id));
            memcpy(locs[count].id, id, strlen(id));

        } else if (strstr(data, "from")) {
            locs[count].status = OFFSET;
            data += 3;
            locs[count].data = malloc(strlen(data));
            memcpy(locs[count].data, data, strlen(data));
            locs[count].id = malloc(strlen(id));
            memcpy(locs[count].id, id, strlen(id));

        } else {
            puts("Something is wrong with status determine");
        }
        count++;
    } fclose(fp);

    // lm->print(lm);
    // for (size_t i = 0; i < line_count; i++) {
    //     printf("Location: %s\nData: %s\n---\n", locs[i].id, locs[i].data);
    // }
    
    stack_item shovel_idx;
    lm->get(lm, "SHOVEL", &shovel_idx);
    s->push(s, shovel_idx);

    while (!s->empty(s)) {
        stack_item top_val;
        s->peek(s, &top_val);
        if (locs[top_val].status == KNOWN) {
            s->pop(s, NULL);
        }
        if (locs[top_val].status == MIDPOINT) {

        }
        if (locs[top_val].status == OFFSET) {

        }
    }

    /* Free everything */
    lm->free(lm);
    s->free(s);
    free_loc_array(locs, line_count);

    return EXIT_SUCCESS;
}
