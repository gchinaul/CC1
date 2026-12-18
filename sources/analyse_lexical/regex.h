#pragma once
#ifndef REGEX_H
#define REGEX_H

/**
  *  gchinaul@student.42nice.fr
  *  2026 42 ft_lex
  *
  */


#include <stdio.h>
#include <string.h>
#include <stdlib.h>

#include "../libft/libft.h"
#include "nfa.h"
#include "posix.h"

#define REGEX_ERROR_LIST \
    ERR(R_NO_ERROR,                  "no error for the moment") \
    ERR(R_ERR_ALLOC,                 "memory failed for allocation") \
    ERR(R_ERR_TOO_LONG,              "regular expression are too long") \
    ERR(R_ERR_TOO_MANY_PAREN,        "parentheses are too many nested") \
    ERR(R_ERR_UNMATCHED_OPEN_PAREN,  "unmatched '(' check the source code") \
    ERR(R_ERR_UNMATCHED_CLOSE_PAREN, "unexpected token ')' check the source code") \
    ERR(R_ERR_EMPTY_ALTERNATIVE,     "empty alternative before '|'") \
    ERR(R_ERR_UNCLOSED_CLASS,        "unclosed '[' character class") \
    ERR(R_ERR_TRAILING_BACKSLASH,    "trailing '\\' with nothing to escape") \
    ERR(R_ERR_MISSING_OPERAND,       "operator with no preceding operand") \
    ERR(R_ERR_EMPTY_REGEX,           "empty regular expression, wtf bro")

#define ERR(name, msg) name,

typedef enum {

    REGEX_ERROR_LIST
    REGEX_ERROR_COUNT

} t_regex_error;

#undef ERR

int *convert_to_postfix(char *regular, t_regex_error *error);
const char *regex_error(t_regex_error error);

#endif
