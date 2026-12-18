#ifndef PARSE_LEX_H
#define PARSE_LEX_H

/**
  *  gchinaul@student.42nice.fr
  *  2026 42 ft_lex
  *
  */


#include <stdio.h>
#include <stdlib.h>
#include <string.h>

#include "../libft/libft.h"

typedef struct lex_rule lex_rule;
typedef struct lex_file lex_file;

struct lex_rule {

    char    *regex;
    char    *C_code;
    int     line_number;
};

struct lex_file {
    lex_rule    *rules;
    int         rule_count;
};

lex_file *parse_file(const char *filename, int *error);
void    free_file(lex_file *lex_file);

#endif
