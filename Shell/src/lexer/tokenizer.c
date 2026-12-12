#include <stddef.h>
#include <stdlib.h>
#include <string.h>
#include "../../includes/lexer.h"
#include "../../includes/tokenizer.h"


void change_state(LexerState *state, LexerState new_state) {
    *state = new_state;
}
//Funciones handle
void handle_normal(char **input, LexerState *state, Token *token) {
    while (is_space(*input)) {
        (*input)++;
    }

    if (**input == '\0') {
        token->type = TOKEN_EOF;
        return;
    }

    if (is_word(*input)) {
        change_state(state, STATE_WORD);
    }else if(is_operator(*input)) {
        change_state(state, STATE_OPERATOR);
    } else {
        return;
    }
}

void handle_word(char **input, LexerState *state, Token *token) {
    char *start = *input;

    while (is_word(*input)) {
        (*input)++;
    }
    size_t length = *input - start;
    token->length = length;

    token->str = malloc(length + 1);

    if (!token->str) {
        return;
    }
    memcpy(token->str, start, length);
    token->str[length] = '\0';
    token->type = TOKEN_WORD;

    if(is_operator(*input)) {
        change_state(state, STATE_OPERATOR);
    } else if (is_space(*input)) {
        change_state(state, STATE_NORMAL);
    } else {
        return;
    }
}

void handle_operator(char **input, LexerState *state, Token *token) {
    char *start = *input;

    while (is_operator(*input)) {
        (*input)++;
    }
    size_t length = *input - start;
    token->length = length;

    token->str = malloc(length + 1);

    if (!token->str) {
        return;
    }
    memcpy(token->str, start, length);
    token->str[length] = '\0';

    if (token->str[0] == '&') {
        if(token->str[1] == token->str[0]) {
            token->type = TOKEN_DOUBLE_AMPERSAND;
        } else {
            token->type = TOKEN_AMPERSAND;
        }
    } else if(token->str[0] == '|') {
        if(token->str[1] == token->str[0]) {
            token->type = TOKEN_DOUBLE_PIPE;
        } else {
            token->type = TOKEN_PIPE;
        }
    }
    

    if(is_word(*input)) {
        change_state(state, STATE_WORD);
    } else if (is_space(*input)) {
        change_state(state, STATE_NORMAL);
    } else {
        return;
    }
}

Token token_factory(char **input) {
    LexerState state = STATE_NORMAL;
    Token token = {0};

    while (1) {
        switch (state) {
            case STATE_NORMAL:
                handle_normal(input, &state, &token);

                if (token.type == TOKEN_EOF) {
                    return token;
                }

                if (state == STATE_NORMAL) {
                    return token;
                }

                break;
            case STATE_WORD: {
                handle_word(input, &state, &token);
                return token;
            }
            case STATE_OPERATOR:
                handle_operator(input, &state, &token);
                return token;
            case STATE_SINGLE_QUOTE:
                return token;

            case STATE_DOUBLE_QUOTE:
                return token;

            case STATE_ESCAPE:
                return token;

            case STATE_SUBSHELL:
                return token;

            case STATE_BACKTICKS:
                return token;
        }
    }
}

Token *tokenize_words(char *input) {
    size_t size = 16;
    size_t num_tokens = 0;

    Token *tokens = malloc(size * sizeof(Token));

    if (!tokens) {
        return NULL;
    }

    while (*input) {

        Token token = token_factory(&input);

        if (token.type == TOKEN_EOF) {
            break;
        }

        if (!token.str) {
            for (size_t i = 0; i < num_tokens; i++) {
                free(tokens[i].str);
            }

            free(tokens);
            return NULL;
        }

        if (num_tokens >= size - 1) {
            size *= 2;

            Token *tmp = realloc(tokens, size * sizeof(Token));

            if (!tmp) {
                free(token.str);

                for (size_t i = 0; i < num_tokens; i++) {
                    free(tokens[i].str);
                }

                free(tokens);
                return NULL;
            }

            tokens = tmp;
        }

        tokens[num_tokens] = token;
        num_tokens++;
    }

    tokens[num_tokens] = (Token){.type = TOKEN_EOF};
    num_tokens++;

    return tokens;
}