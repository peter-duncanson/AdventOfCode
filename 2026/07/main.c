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
    

    char line_buffer[80];
    size_t count = 0;
    while (fgets(line_buffer, sizeof(line_buffer), fp)) {
        // take the first word, this is the ID of the location
        char *id = strtok(line_buffer, " ");
        // the rest of the line is important info
        char *data = strtok(NULL, "\n");

        // add the ID to the hash map along with is index in the array
        hash_map_add(lm, id, count);

        // determine if this location is known, midpoint, or offset
        if (strstr(data, "at")) {
            // the data will be at the end as x,y
            locs[count].status = KNOWN;
            // data += 6;
            // locs[count].data = malloc(strlen(data));
            // memcpy(locs[count].data, data, strlen(data));
            // locs[count].id = malloc(strlen(id));
            // memcpy(locs[count].id, id, strlen(id));
            //
            // char *num = strtok(locs[count].data, ",");
            // locs[count].x = strtol(num, NULL, 10);
            // num = strtok(NULL, "\n");
            // locs[count].y = strtol(num, NULL, 10);
            // locs[count].data = '\0';
            

        } else if (strstr(data, "between")) {
            locs[count].status = MIDPOINT;
            data += 11;

            locs[count].data = malloc(strlen(data));
            memcpy(locs[count].data, data, strlen(data));

            locs[count].id = malloc(strlen(id));
            memcpy(locs[count].id, id, strlen(id));

            locs[count].x = 0;
            locs[count].y = 0;

            for (size_t i = 0; i < strlen(data); i++) {
                if (locs[count].data[i] <= 'A' || locs[count].data[i] >= 'Z') {
                    locs[count].data[i] = ' ';
                }            
            }

        } else if (strstr(data, "from")) {
            locs[count].status = OFFSET;
            data += 3;
            locs[count].data = malloc(strlen(data));
            memcpy(locs[count].data, data, strlen(data));
            locs[count].id = malloc(strlen(id));
            memcpy(locs[count].id, id, strlen(id));

            locs[count].x = 0;
            locs[count].y = 0;

            for (size_t i = 0; i < strlen(data); i++) {
                if (locs[count].data[i] >= 'a' && locs[count].data[i] <= 'z') {
                    locs[count].data[i] = ' ';
                }            
            }
        } else {
            puts("Something is wrong with status determine");
        }
        count++;
    } fclose(fp);

    hash_map_print(lm);
    for (size_t i = 0; i < line_count; i++) {
        printf("Location: %s\nData: %s\nx: %ld\ny: %ld\n---\n",
                locs[i].id, locs[i].data, locs[i].x, locs[i].y);
    }
    

    /* Free everything */
    hash_map_free(lm);
    s->free(s);
    free_loc_array(locs, line_count);

    return EXIT_SUCCESS;
}
