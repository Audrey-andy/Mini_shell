/*
** Universite d'Artois, 2025
** mysh
** File description:
** set and unset builtins
*/

#include "../include/mysh.h"

// Parse une assignation de type name=value
void parse_assignment(char *str, char **name, char **value)
{
    int i = 0;

    while (str[i] && str[i] != '=')
        i++;

    if (str[i] != '=') {
        *name = NULL;
        *value = NULL;
        return;
    }

    *name = malloc(sizeof(char) * (i + 1));
    for (int j = 0; j < i; j++)
        (*name)[j] = str[j];
    (*name)[i] = '\0';

    *value = my_strdup(&str[i + 1]);

}

// Définit une variable locale
void set_builtin(char **command, data *d)
{
    char *name, *value;

    if (command[1] == NULL) {
        print_local_vars(d);
        return;
    }

    char *expanded = expand_variables(command[1], d);

    parse_assignment(command[1], &name, &value);
    free(expanded);

    if (name == NULL) {
        write(2, "set: invalid assignment\n", 24);
        return;
    }

    add_local_var(d, name, value);

    free(name);
    free(value);
}

// Supprime une variable locale
void unset_builtin(char **command, data *d)
{
    if (command[1] == NULL) {
        write(2, "unset: too few arguments\n", 25);
        return;
    }

    remove_local_var(d, command[1]);
}

// Définit une variable d'environnement partagée
void setenv_builtin_new(char **command, data *d)
{
    char *name, *value;

    if (command[1] == NULL) {
        print_shared_vars(d);
        return;
    }

    char *expanded = expand_variables(command[1], d);

    parse_assignment(command[1], &name, &value);
    free(expanded);
    if (name == NULL) {
        write(2, "setenv: invalid assignment\n", 27);
        return;
    }

    set_shared_var(d, name, value);

    free(name);
    free(value);
}

// Supprime une variable d'environnement partagée
void unsetenv_builtin_new(char **command, data *d)
{
    if (command[1] == NULL) {
        write(2, "unsetenv: too few arguments\n", 28);
        return;
    }
    
    remove_shared_var(d, command[1]);
}