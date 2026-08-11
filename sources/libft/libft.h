
#pragma once
#ifndef LIBFT_H
#define LIBFT_H

#include <stdlib.h>

typedef unsigned long ui64_t;
typedef ui64_t size_t;

size_t  ft_strlen(const char *str);

char    *ft_strcpy(char *dst, const char *src);
char    *ft_strdup(const char *str1);

int     ft_strcmp(const char *str1, const char *str2);

#endif
