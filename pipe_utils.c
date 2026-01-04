/*
** Universite d'Artois, 2025
** mysh
** File description:
** utils
*/

#include "include/mysh.h"

// Compte les pipes dans une chaîne
int count_pipe(char *str)
{
    int count_s = 0;
    int a = 0;

    if (my_strlen(str) == 0)
        return (0);
    for (a = 0; str[a]; a++) {
        if (str[a] == '|')
            ++count_s;
    }
    return (count_s + 2);
}

// Sépare une chaîne selon les pipes
char **split_pipe(char *str, char *delim)
{
    char **command = malloc(sizeof(char *) * (count_pipe(str) + 1));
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

// Retire les espaces en début et fin de chaîne
char *clean(char *str)
{
    int start = 0, i = 0, end = 0;
    char *new_str = NULL;

    for (start = 0; str[start] == ' '; start++);
    end = my_strlen(str) - 1; 
    while (end >= start && str[end] == ' ')
        end--;

    int len = end - start + 1;
    new_str = malloc(sizeof(char) * (len + 1)); 
    for (i = 0; start <= end; start++, i++)
        new_str[i] = str[start];
    new_str[i] = '\0';

    return (new_str);
}

// Gère les erreurs de création de pipe
int pipe_error(int fd[2])
{
    if (pipe(fd) == -1) {
        perror("pipe()");
        exit(EXIT_FAILURE);
    }
    return (0);
}
