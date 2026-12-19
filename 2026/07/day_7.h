#ifndef DAY_7_H
#define DAY_7_H

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <stdbool.h>

typedef enum {
    KNOWN,
    MIDPOINT,
    OFFSET
} LocStatus;

typedef struct location {
    char *id;
    char *data;
    ssize_t x;
    ssize_t y;
    LocStatus status;   // 0 = known    1 = midpoint     2 = offset
} Location;

/*
Count the number of lines in the input file, in order to create
a location array of known size.
Rewinds the file pointer when done.
*/
static size_t count_lines(FILE *fp) {
    size_t lines = 0;
    int ch;
    int prev = '\n';

    while ((ch = fgetc(fp)) != EOF) {
        if (ch == '\n') {
            lines++;
        }
        prev = ch;
    }

    if (prev != '\n') {
        lines++;
    }
    
    rewind(fp);

    return lines;
}

/*
Pass in the unknown middle, and the two known locations to update the
middle as known.
*/
static inline void resolve_midpoint(Location *mid, Location *a, Location *b)
{
    int x1 = (a->x >= b->x) ? a->x : b->x;
    int x2 = (a->x >= b->x) ? b->x : a->x;
    int y1 = (a->y >= b->y) ? a->y : b->y;
    int y2 = (a->y >= b->y) ? b->y : a->y;
    mid->x = (x2 - x1) / 2;
    mid->y = (y2 - y2) / 2;
}

/*
Pass in Location a (unknown) and Location b (known), where a is defined
as offset from b
*/
static inline void resolve_offset(Location *a, Location *b, int off_x, int off_y)
{
    a->x = b->x + off_x;
    a->y = b->y + off_y;
}

/*
Initialize the list of locations by allocating memory for the ID, setting
coordinates to 0 and status to -1
*/
// static void init_loc_array(Location *locs, size_t size, FILE *fp, void *lm)
// {
//     // OPEN THE FILE AND PARSE
//     // buffer to hold the current line
//     char line_buffer[80];
//     // index to know where to place the next location in the location array
//     size_t count = 0;
//
//     // go through the file line by line
//     while (fgets(line_buffer, sizeof(line_buffer), fp)) {
//         // take the first word, this is the ID of the location
//         char *id = strtok(line_buffer, " ");
//         // the rest of the line is important info
//         char *data = strtok(NULL, "\n");
//
//         // add the ID to the hash map along with is index in the array
//         lm->add(lm, id, count);
//
//         // determine if this location is known, midpoint, or offset
//         if (strstr(data, "at")) {
//             // the data will be at the end as x,y
//             locs[count].status = KNOWN;
//
//         } else if (strstr(data, "between")) {
//             // the data will be at the 
//             locs[count].status = MIDPOINT;
//
//
//         } else if (strstr(data, "from")) {
//             locs[count].status = OFFSET;
//         } else {
//             puts("Something is wrong with status determine");
//         }
//         locs[count].data = malloc(strlen(data));
//         memcpy(locs[count].data, data, strlen(data));
//         locs[count].id = malloc(strlen(id));
//         memcpy(locs[count].id, id, strlen(id));
//         count++;
//     } fclose(fp);
// }

static void free_loc_array(Location *loc_array, size_t size)
{
    for (size_t i = 0; i < size; i++) {
        free(loc_array[i].data);
        free(loc_array[i].id);
    }
}

#endif // DAY_7_H
