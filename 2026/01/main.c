#include <stdio.h>
#include <stdlib.h>

int main(void)
{
    char data;
    int out_array[100];
    size_t count = 0;

    FILE *fp = fopen("test.txt", "r");
    if (fp == NULL) {
        printf("File could not be opened.\n");
        exit(EXIT_FAILURE);
    }

    while ((data = getc(fp)) != EOF) {
        if (data != '\n') {
            out_array[count++] = data - 48;
        }
    }

    for (size_t i = 0; i < count; i++) {
        printf("%d", out_array[i]);
    }
    puts("");
    
    fclose(fp);
    return EXIT_SUCCESS;
}
