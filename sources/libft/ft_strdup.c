
#include "libft.h"

char *ft_strdup(const char *str1) {

    char *copy;
    size_t len;

    len = ft_strlen(str1);
    copy = (char *)malloc(sizeof(char) * (len + 1));

    if (copy == NULL) {
        return (NULL);
    }

    ft_strcpy(copy, str1);

    return (copy);
}
