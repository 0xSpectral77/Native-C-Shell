#include <stdlib.h>
#include <string.h>
#include <stdio.h>
#include <stddef.h>


char *wait_for_input(FILE *stream) {
    size_t size = 128;
    size_t actual = 0;

    char *input = malloc(size);

    if (!input) {
        return NULL;
    }
    while (1) {

        if(fgets(input+actual, size-actual, stream) == NULL) {
            if(feof(stdin) && actual > 0) {
                return input;
            }
            free(input);
            return NULL;
        }

        actual += strlen(input+actual);

        if (actual > 0 && input[actual -1] == '\n') {
            input[actual - 1] = '\0';
            return input;
        }

        if ((actual+1) >= size) {
            char *tmp = realloc(input, size*2);
            if (!tmp) {
                free(input);
                return NULL;
            }
            input = tmp;
            size*=2;
        }
    }
}




