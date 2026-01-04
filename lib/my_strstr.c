/*
** Universite d'Artois, 2025
** mysh
** File description:
** my_strstr
*/
#include "../include/mysh.h"

// Recherche needle dans haystack
char *my_strstr(char *haystack, char *needle)
{
    int i, j;

    if (!haystack || !needle)
        return (NULL);

    if (needle[0] == '\0')
        return (haystack);

    for (i = 0; haystack[i]; i++) {
        j = 0;
        while (haystack[i + j] && needle[j] && haystack[i + j] == needle[j])
            j++;
        if (needle[j] == '\0')
            return (&haystack[i]);
    }
    
    return (NULL);
}