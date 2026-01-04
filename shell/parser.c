/*
** Universite d'Artois, 2025
** mysh
** File description:
** parsing input
*/

#include "../include/mysh.h"

// Compte les points-virgules dans une chaîne
int count_semicolon(char *str)
{
    int count_s = 0;
    int a = 0;

    if (my_strlen(str) == 0)
        return (0);
    for (a = 0; str[a]; a++) {
        if (str[a] == ':' || str[a] == ';')
            ++count_s;
    }
    return (count_s + 2);
}

// Sépare une commande avec un délimiteur
char **split_cmd(char *str, char *delim)
{
    char **command = malloc(sizeof(char *) * (count_semicolon(str) + 1));
    char *token = strtok(str, delim);
    int i = 0;

    while (token) {
        command[i] = my_strdup(token);
        token = strtok(NULL, delim);
        i++;
    }
    command[i] = NULL;
    return (command);
}

// Décompose une chaîne en tableau
char **decompose(char *str, char *delim)
{
    char **command = malloc(sizeof(char *) * (count_space(str) + 1));
    char *token = strtok(str, delim);
    int i = 0;

    while (token) {
        command[i] = my_strdup(token);
        token = strtok(NULL, delim);
        i++;
    }
    command[i] = NULL;
    return (command);
}

// Décompose le PATH
char **decompose_path(char *str, char *delim)
{
    char **command = malloc(sizeof(char *) * (count_semicolon(str)));
    char *token = NULL;
    int i = 0;

    token = strtok(str, delim);
    while (token) {
        command[i] = my_strdup(token);
        token = strtok(NULL, delim);
        ++i;
    }
    //command[i] = malloc(sizeof(char) * 1);
    command[i] = NULL;
    return (command);
}

// Affiche les arguments
void print_arg(char **argv)
{
    while (*argv) {
        my_putstr(*argv, 1);
        write(1, "\n", 1);
        argv++;
    }
}
