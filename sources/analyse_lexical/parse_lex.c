/**
 *
 *  gestion of the lexer file (check, read, write)
 *
 *  gchinaul@student.42nice.fr
 *  2026 42 ft_lex
 */

#include "parse_lex.h"

static char*
load_secure_file(const char *filename, int *error) {

    FILE    *file;
    long    length;
    char    *buffer;
    size_t  read_bytes;

    file = fopen(filename, "r");

    if (!file) {

        *error = 1;
        return (NULL);
    }

    if (fseek(file, 0, SEEK_END) != 0) {

        fclose(file);
        *error = 1;
        return (NULL);
    }

    length = ftell(file);

    if (length < 0) {
        fclose(file);
        *error = 1;
        return (NULL);
    }

    if (fseek(file, 0, SEEK_SET) != 0) {
        fclose(file);
        *error = 1;
        return (NULL);
    }

    buffer = malloc(length + 1);

    if (!buffer) {
        fclose(file);
        *error = 1;
        return (NULL);
    }

    read_bytes = fread(buffer, 1, length, file);
    buffer[read_bytes] = '\0';
    
    fclose(file);
    *error = 0;

    return (buffer);
}

static char*
trim_string_spaces(char *str) {

    char *end;

    while (*str == ' ' || *str == '\t' || *str == '\r' || *str == '\n')
        str++;

    if (*str == '\0')
        return str;

    end = str + ft_strlen(str) - 1;

    while (end > str && (*end == ' ' || *end == '\t' || *end == '\r' || *end == '\n')) {
        *end = '\0';
        end--;
    }

    return (str);
}

static char*
strip_quotes(char *str) {

    size_t len;
    len = ft_strlen(str);

    if (len >= 2 && str[0] == '"' && str[len - 1] == '"') {

        str[len - 1] = '\0';
        return (ft_strdup(str + 1));
    }

    return (ft_strdup(str));
}

lex_file*
parse_file(const char *filename, int *error) {

    char        saved_char;
    char        *content;
    char        *ptr;
    char        *p;
    char        *line_start;
    char        *trimmed;
    char        *sep;
    char        *regex_str;
    char        *code_str;
    lex_file    *lex_f;
    int         line_num;
    int         section;
    int         cap_rules;
    int         in_quotes;

    content = load_secure_file(filename, error);
    
    if (*error) {
        return (NULL);
    }

    lex_f = malloc(sizeof(lex_file));

    if (!lex_f) {

        free(content);
        *error = 1;
        return (NULL);
    }

    cap_rules = 16;
    lex_f->rule_count = 0;
    lex_f->rules = malloc(cap_rules * sizeof(lex_rule));

    if (!lex_f->rules) {

        free(lex_f);
        free(content);

        *error = 1;
        return (NULL);
    }

    section = 0;
    line_num = 1;
    ptr = content;
    line_start = ptr;

    while (*ptr != '\0') {

        if (*ptr == '\n' || *ptr == '\0') {

            saved_char = *ptr;
            *ptr = '\0';

            if (ft_strcmp(line_start, "%%") == 0) {
                section++;
            }

            else if (section == 1) {

                trimmed = trim_string_spaces(line_start);

                if (trimmed[0] != '\0' && !(trimmed[0] == '/' && trimmed[1] == '/')) {

                    sep = NULL;
                    regex_str = NULL;
                    code_str = NULL;

                    if (ft_strcmp(trimmed, "|") == 0) {
                        regex_str = ft_strdup("|");
                        code_str = ft_strdup("");
                    }

                    else {

                        p = trimmed;
                        in_quotes = 0;

                        while (*p != '\0') {

                            if (*p == '"') {

                                in_quotes = !in_quotes;
                            }

                            else if (!in_quotes && (*p == ' ' || *p == '\t')) {
                                sep = p;
                                break;
                            }

                            p++;
                        }

                        if (sep) {

                            *sep = '\0';
                            regex_str = strip_quotes(trim_string_spaces(trimmed));
                            code_str = ft_strdup(trim_string_spaces(sep + 1));
                        }

                        else {

                            regex_str = strip_quotes(trim_string_spaces(trimmed));
                            code_str = ft_strdup("");
                        }
                    }

                    if (lex_f->rule_count >= cap_rules) {

                        lex_rule *new_rules;
                        cap_rules *= 2;
                        new_rules = realloc(lex_f->rules, cap_rules * sizeof(lex_rule));

                        if (!new_rules) {

                            free(regex_str);
                            free(code_str);
                            break;
                        }

                        lex_f->rules = new_rules;
                    }

                    lex_f->rules[lex_f->rule_count].regex = regex_str;
                    lex_f->rules[lex_f->rule_count].C_code = code_str;
                    lex_f->rules[lex_f->rule_count].line_number = line_num;
                    lex_f->rule_count++;
                }
            }

            *ptr = saved_char;
            line_start = ptr + 1;

            if (saved_char == '\n') {
                line_num++;
            }
        }

        ptr++;
    }

    free(content);
    *error = 0;

    return (lex_f);
}

void
free_file(lex_file *lex_file) {

    int i;

    if (!lex_file)
        return ;

    if (lex_file->rules) {

        i = 0;
        while (i < lex_file->rule_count) {

            free(lex_file->rules[i].regex);
            free(lex_file->rules[i].C_code);
            i++;

        }

        free(lex_file->rules);
    }

    free(lex_file);

}
