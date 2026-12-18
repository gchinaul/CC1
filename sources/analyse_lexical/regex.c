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
    int     count;
    int     negated;
    int     *buffer;
    int     *dst;
    int     *class_len;
    size_t  alloc;

    if (regular == NULL || error == NULL) {
        return (NULL);
    }

    alloc = 8000;
    buffer = malloc(alloc * sizeof(int)); /* dynamize : buffer optimization for flexible memory area */
    
     if (buffer == NULL) {

         *error = R_ERR_ALLOC;

         return (NULL);
     }

    ptr = tab;
    dst = buffer;
    number_alternatives = 0;
    number_atom = 0;
    count = 0;


    if (ft_strlen(regular) >= alloc / 2) {
        
        *error = R_ERR_TOO_LONG;

        free(buffer);
        return (NULL);
    }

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
                    *dst++ = choice_state;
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

                class_len = dst++;
                count = 0;

                negated = 0;
                
                if (*regular == '^') {

                    negated = 1;
                    regular++;
                }

                while (*regular != '\0' && *regular != ']') {

                    if (*regular == '[' && *(regular + 1) == ':') {

                        if (posix_class_append(&regular, &dt, &count))
                            continue;
                    }
                 
                    if (*regular == '-' && count > 0 && *(regular + 1) != '\0' && *(regular + 1) != ']') {
                        
                        char start = *(dst - 1);
                        char end = *(regular + 1);
                    
                        if (start <= end) {
                    
                            char current = start + 1;

                            while (current <= end) {
                                
                                *dst++ = (unsigned char)current;
                                count++;
                                current++; 
                            }

                            regular += 2;
                            continue;
                        }
                    }

                    *dst++ = (unsigned char)*regular;
                    count++;
                    regular++;
                }

                if (*regular == '\0') {
                 
                    *error = R_ERR_UNCLOSED_CLASS;

                    free(buffer);
                    return (NULL);
                }

                if (count == 0) {

                     *error = R_ERR_EMPTY_REGEX;

                     free(buffer);
                     return (NULL);
                 }

                *class_len = negated ? -count : count;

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
    
    *dst = postfix_end;
    *error = R_NO_ERROR;
    return (buffer);
}

