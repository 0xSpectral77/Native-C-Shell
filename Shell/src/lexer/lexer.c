

#include "../../includes/lexer.h"

bool is_space(char *input) {
    if (isspace((unsigned char)*input)) {
        return true;
    }
    return false;
}

bool is_quote(const char *input) {
    if (*input == '\'' || *input == '"') {
        return true;
    }

    return false;
}

bool is_escape(const char *input) {
    return *input == '\\';
}

bool is_operator(char *input) {
    if (*input == '|' || *input == '&' ||
        *input == '>' || *input == '<') {
        return true;
    }
    return false;
}

bool is_word(char *input) {
    if (*input != '\0' &&
        !is_space(input) &&
        !is_quote(input) &&
        !is_escape(input) &&
        !is_operator(input)) {
        return true;
    }
    return false;
}

