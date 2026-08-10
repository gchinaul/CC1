/**
 *  Thompson's contruction algorithm
 *  Regular expression into an NFA (nondeterministic finite automaton)
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 */

#include "regex.h"

const char*
regex_error(t_regex_error error) {

#define ERR(name, msg) msg,
    
    static const char *messages[] = {
        REGEX_ERROR_LIST
    };

#undef ERR

    if (error < 0 || error >= REGEX_ERROR_COUNT) {

        return ("unknow error bro");   
    }

    return (messages[error]);
}

int*
convert_to_postfix(char *regular, t_regex_error *error)
{
    struct {

       int number_alternatives;
       int number_atom;

    } tab[100], *ptr;

    int     number_alternatives;
    int     number_atom;
    int     *len_slot;
    int     count;
    int     *buffer;
    int     *dst;
    size_t  alloc;

    alloc = 8000;
    buffer = malloc(alloc * sizeof(int)); /* dynamize : buffer optimization for flexible memory area */
    ptr = tab;
    dst = buffer;
    number_alternatives = 0;
    number_atom = 0;
    count = 0;

    if (buffer == NULL) {

        *error = R_ERR_ALLOC;

        return (NULL);
    }

    if (ft_strlen(regular) >= alloc / 2) {
        
        *error = R_ERR_TOO_LONG;

        free(buffer);
        return (NULL);
    }

    len_slot = dst++;

    while (*regular != '\0') {

        switch (*regular) {

            case '\\':

                regular++;

                if (*regular == '\0') {

                    *error = R_ERR_TRAILING_BACKSLASH;

                    free(buffer);
                    return (NULL);
                }

                if (number_atom > 1) {

                    --number_atom;
                    *dst++ = concatenation_state;
                }

                *dst++ = (unsigned char)*regular;
                number_atom++;
                break;

            case '(':

                if (number_atom > 1) {
                    --number_atom;
                    *dst++ = concatenation_state;   /* concatenation ope in an automaton */
                }

                if (ptr >= tab + 100) {
                 
                    *error = R_ERR_TOO_MANY_PAREN;

                    free(buffer);
                    return (NULL);
                }
                
                ptr->number_alternatives = number_alternatives;
                ptr->number_atom = number_atom;
                
                ptr++;
                number_alternatives = 0;
                number_atom = 0;
                break;

            case '|':

                if (number_atom == 0) {

                    *error = R_ERR_EMPTY_ALTERNATIVE;

                    free(buffer);
                    return (NULL);
                }

                while (--number_atom > 0) {
                    *dst++ = concatenation_state;
                }

                number_alternatives++;
                break;

            case ')':

                if (ptr == tab) {
                 
                    *error = R_ERR_UNMATCHED_CLOSE_PAREN;

                    free(buffer);
                    return (NULL);
                }

                if (number_atom == 0) {
                 
                    *error = R_ERR_EMPTY_ALTERNATIVE;

                    free(buffer);
                    return (NULL);
                }

                while (--number_atom > 0)
                    *dst++ = concatenation_state;

                while (number_alternatives > 0) {
                    *dst++ = concatenation_state;
                    number_alternatives--;
                }

                --ptr;
                number_alternatives = ptr->number_alternatives;
                number_atom = ptr->number_atom;

                number_atom++;
                break;

            case '[':

                if (number_atom > 1) {
                    --number_atom;
                    *dst++ = concatenation_state;
                }

                regular++;
                *dst++ = class_state;

                while (*regular != '\0' && *regular != ']') {
                    *dst++ = (unsigned char)*regular;
                    count++;
                    regular++;
                }

                if (*regular == '\0') {
                 
                    *error = R_ERR_UNCLOSED_CLASS;

                    free(buffer);
                    return (NULL);
                }

                *len_slot = count;

                number_atom++;
                break;

            case '.':

                if (number_atom > 1) {

                    --number_atom;
                    *dst++ = concatenation_state;
                
                }

                *dst++ = class_state;
                *dst++ = 0;
                number_atom++;

                break;

            /* fall-through of case for operators */
            
            case '*':
            case '+':
            case '?':

                if (number_atom == 0) {
                 
                    *error = R_ERR_MISSING_OPERAND;

                    free(buffer);
                    return (NULL);
                }

                if (*regular == '*') {

                    *dst++ = star_state;

                }

                else if (*regular == '+') {

                    *dst++ = plus_state;
                }

                else {

                    *dst++ = hook_state;
                }

                break;

            default:

                if (number_atom > 1) {
                    --number_atom;
                    *dst++ = concatenation_state;
                }

                *dst++ = (unsigned char)*regular;
                number_atom++;
                break;
        }

        regular++;
    }

    if (ptr != tab) {
     
        *error = R_ERR_UNMATCHED_OPEN_PAREN;

        free(buffer);
        return (NULL);
    }

    if (number_atom == 0) {

        *error = R_ERR_EMPTY_REGEX;

        free(buffer);
        return (NULL);
    }

    while (--number_atom > 0) {
        *dst++ = concatenation_state;
    }

    while (number_alternatives > 0) {
        *dst++ = choice_state;
        number_alternatives--;
    }

    *error = R_NO_ERROR;
    return (buffer);
}

