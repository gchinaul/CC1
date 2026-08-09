/**
 *  Thompson's contruction algorithm
 *  Regular expression into an NFA (nondeterministic finite automaton)
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 */

#include "regex.h"

struct {
    int number_alternatives;
    int number_atom;

}   tab[100], *ptr;

char*
convert_to_postfix(char *regular)
{
    int     number_alternatives;
    int     number_atom;
    size_t  alloc;
    size_t  len;
    char    *buffer;
    char    *dst;

    alloc = 8000;
    len = 0;
    buffer = malloc(alloc); /* dynamize : buffer optimization for flexible memory area */
    ptr = tab;
    dst = buffer;
    number_alternatives = 0;
    number_atom = 0;

    if (buffer == NULL) {
        return (NULL);
    }

    if (ft_strlen(regular) >= alloc / 2) {
        return (NULL);
    }

    while (*regular != '\0') {

        switch (*regular) {

            case '(':

                if (number_atom > 1) {
                    --number_atom;
                    *dst++ = '.';   /* concatenation operation in an automaton */
                }

                if (ptr >= tab + 100)
                    return (NULL);
                
                ptr->number_alternatives = number_alternatives;
                ptr->number_atom = number_atom;
                
                ptr++;
                number_alternatives = 0;
                number_atom = 0;
                break;

            case '|':

                if (number_atom == 0) {
                    return (NULL);
                }

                while (--number_atom > 0) {
                    *dst++ = '.';
                }

                number_alternatives++;
                break;

            case ')':

                if (ptr == tab)
                    return (NULL);

                if (number_atom == 0)
                    return (NULL);

                while (--number_atom > 0)
                    *dst++ = '.';

                while (number_alternatives > 0) {
                    *dst++ = '.';
                    number_alternative--;
                }

                --ptr;
                number_alternatives = ptr->number_alternatives;
                number_atom = ptr->number_atom;

                number_atom++;
                break;

            /* fall-through of case for operators */
            
            case '*':
            case '+':
            case '?':

                if (number_atom == 0)
                    return (NULL);

                *dst++ = *regular;

                number_atom++;
                break;
        }

    }

    return (buffer);
}
