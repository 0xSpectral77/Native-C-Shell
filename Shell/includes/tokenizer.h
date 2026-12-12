#ifndef TOKENIZER_H
#define TOKENIZER_H

#include "lexer.h"
#include <stddef.h>

// Definición de tipos de token
typedef enum {
    TOKEN_WORD,
    TOKEN_PIPE,
    TOKEN_DOUBLE_PIPE,
    TOKEN_OR,
    TOKEN_AMPERSAND,
    TOKEN_DOUBLE_AMPERSAND,
    TOKEN_AND,
    TOKEN_REDIRECT_OUT,
    TOKEN_REDIRECT_APPEND,
    TOKEN_REDIRECT_IN,
    TOKEN_HEREDOC,
    TOKEN_SEMICOLON,
    TOKEN_LPAREN,
    TOKEN_RPAREN,
    TOKEN_EOF
} TokenType;

// Definición de la estructura Token
typedef struct Token {
    char *str;
    TokenType type;
    size_t length;
} Token;

void change_state(LexerState *state, LexerState new_state);
void handle_normal(char **input, LexerState *state, Token *token);
void handle_word(char **input, LexerState *state, Token *token);

// Generación de tokens
Token token_factory(char **input);
Token *tokenize_words(char *input);

#endif // TOKENIZER_H