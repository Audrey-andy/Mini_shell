/*
** Universite d'Artois, 2025
** mysh
** File description:
** strcmp function
*/

#include "../include/mysh.h"
#include <stdio.h>

// Compare deux chaînes de caractères
int my_strcmp(char const *s1, char const *s2)
{
    int i = 0, a = 0, b = 0;

    if (my_strlen(s1) != my_strlen(s2)) {
        b = 1;
        return (1);
    }
    if (my_strlen(s1) == 0 || my_strlen(s2) == 0) {
        b = 1;
        return (b);
    }
    while (i < my_strlen(s1) && a < my_strlen(s2)) {
        if (s1[i++] != s2[a++]) {
            b = 1;
            return (b);
        }
    }
    return (0);
}

// Compare n caractères de deux chaînes
int my_strncmp(char const *s1, char const *s2, int n)
{
    int b = 0;
    int a = 0;

    for (int i = 0; s1[i] != '\0' && i < n ; i++, a++) {
        if (s1[i] == s2[a])
            b = 0;
        else {
            b = 1;
            return (b);
        }
    }
    return (b);
}