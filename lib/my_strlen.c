/*
** Universite d'Artois, 2025
** mysh
** File description:
** my_strlen
*/

#include "../include/mysh.h"

// Calcule la longueur d'une chaîne
int my_strlen(char const *str)
{
    int count = 0;

    if (!str)
        return (0);
    while (*str) {
        count++;
        str++;
    }
    return (count);
}
