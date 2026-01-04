/*
** Universite d'Artois, 2025
** mysh
** File description:
** operations about the path
*/

#include "../include/mysh.h"

// Récupère l'index d'une variable d'environnement
int getenv_variable(char *var, char **env)
{
    int i = 0;

    for (i = 0; env[i]; i++) {
        if (my_strncmp(env[i], var, my_strlen(var)) == 0)
            break;
    }
    return (i);
}

// Recherche un binaire dans le PATH
char *exec_without_path(char **new_path, char **command)
{
    int i = 0;
    char *binary = NULL;

    for (i = 0; new_path[i]; i++) {
        binary = malloc(sizeof(char) *
                    (my_strlen(new_path[i]) + 1 + my_strlen(command[0]) + 1));
        binary[0] = '\0';
        binary = my_strcat(binary, new_path[i]);
        binary = my_strcat(binary, "/");
        binary = my_strcat(binary, command[0]);
        if (access(binary, F_OK) == 0)
            break;
        free(binary);
        binary = NULL;
    }
    if (binary == NULL && command[0][0] != '.') {
        my_putstr(command[0], 2);
        my_putstr(": Command not found.\n", 2);
    }
    return (binary);
}

// Récupère le chemin complet d'un binaire
void get_binary_path(char **command, char **env, data *d)
{
    char *path;
    char **new_path = NULL;
    path = get_shared_var(d, "PATH");
    if (path == NULL)
        path = my_strdup(env[getenv_variable("PATH=", env)]);
    if (path == NULL)
        path = my_strdup(DEF);
    if (command[0][0] == '.' && command[0][1] == '/')
        return;  
    if (command[0][0] == '/')
        return; 
    if (command[0][0] != '\0') {
        new_path = decompose_path(path, ":");
        free(path);
        
        command[0] = exec_without_path(new_path, command);
        
        free_array(new_path);
    }
}