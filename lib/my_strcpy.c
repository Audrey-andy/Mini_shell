/*
** Universite d'Artois, 2025
** mysh
** File description:
** strcpy function
*/

#include "../include/mysh.h"

// Copie src dans dest
char *my_strcpy(char *dest, char const *src)
{
    int i;

    if (!dest || !src)
        return (NULL);
    for (i = 0; src[i]; i++)
        dest[i] = src[i];
    dest[i] = '\0';
    return (dest);
}

// Copie n caractères de src dans dest
char *my_strncpy(char *dest, char const *src, int n)
{
    int i;
    
    if (!dest || !src)
        return (NULL);
    for (i = 0; i < n && src[i]; i++)
        dest[i] = src[i];
    for (; i < n; i++)
        dest[i] = '\0';
    return (dest);
}