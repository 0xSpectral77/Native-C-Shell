#include <stdio.h>
#include <stdlib.h>
#include "../../includes/input.h"
#include "../../includes/prompt.h"
#include "../../includes/tokenizer.h"

int main(void) {
    while (1) {
        display_prompt();

        char *input = wait_for_input(stdin);

        if (input == NULL) {
            break;
        }

        size_t count = 0;
        Token *parsed = tokenize_words(input);

        if (parsed == NULL) {
            free(input);
            continue;
        }

        for (size_t i = 0; parsed[i].type != TOKEN_EOF; i++) {
            printf("Token[%zu]: %s\n", i, parsed[i].str);
            free(parsed[i].str);
        }

        free(parsed);
        free(input);
    }

    return 0;
}