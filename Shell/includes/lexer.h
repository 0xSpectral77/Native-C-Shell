#ifndef LEXER_H
#define LEXER_H

#include <ctype.h>
// Definición de estados léxicos
typedef enum {
    STATE_NORMAL,
    STATE_WORD,
    STATE_OPERATOR,
    STATE_SINGLE_QUOTE,
    STATE_DOUBLE_QUOTE,
    STATE_ESCAPE,
    STATE_SUBSHELL,
    STATE_BACKTICKS
} LexerState;

// Funciones de identificación de caracteres
bool is_space(char *input);
bool is_quote(const char *input);
bool is_escape(const char *input);
bool is_operator(char *input);
bool is_word(char *input);

// Procesamiento de estados


#endif


