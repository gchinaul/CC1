/**
 *
 * POSIX class for ft_lex project
 *
 * gchinaul@student.42nice.fr
 * 2026 42 ft_lex
 *
 */

#include "posix.h"
#include <stddef.h>
#include <string.h>

typedef struct s_char_range {

    unsigned char first;
    unsigned char last;

}   t_char_range;

typedef struct s_posix_class {

    const char          *name;
    const t_char_range  *ranges;
    size_t              range_count;

}   t_posix_class;


static const t_char_range g_alnum[] = {

    {'a', 'z'}, {'A', 'Z'}, {'0', '9'}
};

//to do
