/*
** Universite d'Artois, 2025
** mysh
** File description:
** my_strdup
*/

#include "../include/mysh.h"

// Duplique une chaîne de caractères
char *my_strdup(char const *src)
{
    int b = my_strlen(src);
    char *str = malloc(sizeof(char) * (b + 1));
    int i = 0;

    while (i < b) {
        str[i] = src[i];
        i++;
    }
    str[i] = '\0';
    return (str);
}
