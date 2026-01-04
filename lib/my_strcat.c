/*
** Universite d'Artois, 2025
** mysh
** File description:
** strcat function
*/

#include "../include/mysh.h"

// Concatène src à la fin de dest
char *my_strcat(char *dest, char const *src)
{
    int len = my_strlen(dest);

    my_strcpy(dest + len, src);
    dest[len + my_strlen(src)] = '\0';
    return (dest);
}

// Concatène nb caractères de src à la fin de dest
char *my_strncat(char *dest, char const *src, int nb)
{
    int a;
    int b = my_strlen(dest);
    int nbr = nb;

    for (a = 0; a < nbr; a++)
        dest[b + a] = src[a];
    dest[b + a] = '\0';
    return (dest);
}
