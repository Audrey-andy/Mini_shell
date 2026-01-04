/*
** Universite d'Artois, 2025
** mysh
** File description:
** clean str
*/

#include "include/mysh.h"
#include <stdio.h>

// Nettoie une chaîne en retirant les espaces superflus
char *clean_str(char *str)
{
    int a = 0, i = 0;
    char *new_str = NULL;

    for (a = 0; str[a] == 32; a++);
    new_str = malloc(sizeof(char) * (my_strlen(str) - a));
    for (; str[a] != '\0'; a++) {
        while (str[a] == ' ' || str[a] == '\n') a++;
        new_str[i++] = str[a];
    }
    new_str[i] = '\0';
    return (new_str);
}

// Remplace les caractères après '>'
void replace(char *c)
{
    if (*c == '>') {
        while (*c != '\0') {
            *c = ' ';
            c++;  
        }
    }
}

// Ajoute des espaces (fonction inutilisée)
char *put_spaces(char *str)
{
    return (str);
}

// Compte les espaces dans une chaîne
int count_space(char *str)
{
    int count = 0;
    int i = 0;

    if (my_strlen(str) == 0)
        return (0);
    for (i = 0; str[i]; i++) {
        if (str[i] == ' ')
            ++count;
    }
    return (count + 2);
}
