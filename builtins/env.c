/*
** Universite d'Artois, 2025
** mysh
** File description:
** Gestion des variables d'environnement
*/

#include "../include/mysh.h"

// Crée une variable d'environnement en concaténant var et pwd
char *create_var(int space, char *pwd, char *var)
{
    char *buf = NULL;

    buf = malloc(sizeof(char) * (my_strlen(pwd) + space));
    buf[0] = '\0';
    my_strcat(buf, var);
    my_strcat(buf, pwd);
    return (buf);
}

// Ajoute les variables manquantes (PATH, PWD, HOME, OLDPWD)
char *add_missing_var(char *missing_var, __attribute__((unused)) char **env)
{
    char *buf = NULL;
    char *pwd = my_pwd();

    if (my_strcmp(missing_var, "$PATH") == 0) {
        buf = my_strdup(DEF);
        return (buf);
    }
    if (my_strcmp(missing_var, "$PWD") == 0)
        return (create_var(6, pwd, "PWD="));
    if (my_strcmp(missing_var, "$HOME") == 0) {
        buf = malloc(sizeof(char) * (my_strlen("HOME=") + 11));
        my_strcpy(buf, "HOME=");
        my_strcat(buf, "/home/obine");
        return (buf);
    }
    if (my_strcmp(missing_var, "$OLDPWD") == 0)
        return (create_var(9, pwd, "OLDPWD="));
    return (NULL);
}

// Vérifie si une variable existe dans env
void confirm_var(char **env, char *variables[], int i)
{
    if (my_strncmp(env[i], "PATH=", 5) == 0)
        variables[0] = NULL;
    if (my_strncmp(env[i], "PWD=", 4) == 0)
        variables[1] = NULL;
    if (my_strncmp(env[i], "HOME=", 5) == 0)
        variables[2] = NULL;
    if (my_strncmp(env[i], "OLDPWD=", 7) == 0)
        variables[3] = NULL;
}

// Construit la liste d'environnement avec les variables essentielles
list_t *my_env(char **env)
{
    list_t *env_li = create_list();
    char *variables[] = {"$PATH", "$PWD", "$HOME", "$OLDPWD", NULL};

    for (int i = 0; env[i]; i++) {
        env_li = insert_in_tail(my_strdup(env[i]), env_li);
        confirm_var(env, variables, i);
    }
    // Ajoute les variables manquantes
    for (int i = 0; i < 4; i++) {
        if (variables[i] != NULL)
            env_li = insert_in_tail(add_missing_var(variables[i], env),
            env_li);
    }
    return (env_li);
}
