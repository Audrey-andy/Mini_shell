/*
** Universite d'Artois, 2025
** mysh
** File description:
** all about my cd builtin
*/

#include "../include/mysh.h"

// Compte le nombre d'arguments
int count_args(char **command)
{
    int count = 0;

    for (int i = 0; command[i]; i++, count++);
    return (count);
}

// Met à jour une variable dans l'environnement
list_t *update_my_env(list_t *mod_env, char *var)
{
    char *str = my_pwd();

    mod_env = update_env(mod_env, var, str);
    free(str);
    str = NULL;
    return (mod_env);
}

// Gère les options récurrentes (~ et -)
char *recurrent_opt(char **command, list_t *mod_env)
{
    char *path = NULL;
    char *tmp = NULL;
    
    if (my_strncmp(command[1], "~", 1) == 0) {
        tmp = get_var("HOME", mod_env);
        if (tmp)
            path = my_strdup(tmp);  
    } else if (my_strcmp(command[1], "-") == 0) {
        tmp = get_var("OLDPWD", mod_env);
        if (tmp)
            path = my_strdup(tmp);  
    } else {
        path = command[1];  
    }
    
    return (path);
}

// Vérifie et récupère le chemin
char *check_path(char **command, list_t *mod_env)
{
    char *path = NULL;
    int nb_args = count_args(command);

    switch (nb_args) {
    case 1:
        path = get_var("HOME", mod_env);
        break;
    case 2:
        path = recurrent_opt(command, mod_env);
        break;
    default:
        write(2, "cd: Too many arguments.\n", 24);
        break;
    }
    return (path);
}

// Gère la commande cd
list_t *cd_builtin(char **command, list_t *mod_env, data *d)  
{
    char *path = NULL;
    char *str1 = my_pwd();
    int should_free_path = 0;

    if ((path = check_path(command, mod_env)) == NULL)
        return (NULL);

    if (count_args(command) == 2 && 
        (my_strncmp(command[1], "~", 1) == 0 || my_strcmp(command[1], "-") == 0)) {
        should_free_path = 1;  
    }

    if (access(path, F_OK) == -1) {
        write(2, command[1], my_strlen(command[1]));
        write(2, INEXISTING_FILE, 29);
        free(str1);
        return (NULL);
    } 
    
    if (access(path, R_OK) == -1) {
        write(2, ACCESS_DENIED, 19);
        free(str1);
        return (NULL);
    }
    
    if (is_dir(path) != 0) {
        my_putstr(command[1], 2);
        my_putstr(": Not a directory.\n", 2);
        free(str1);
        return(NULL);
    }
    

    mod_env = update_env(mod_env, "OLDPWD", str1);
    set_shared_var(d, "OLDPWD", str1);  

    if (chdir(path) != -1) {
        char *new_pwd = my_pwd();

        mod_env = update_my_env(mod_env, "PWD");
        set_shared_var(d, "PWD", new_pwd);  
        free(new_pwd);
    } else {
        write(2, "cd: chdir() failed\n", 19);  
        if (should_free_path) free(path);
        free(str1);  
        return (NULL);  
    }
    if (should_free_path) free(path);
    free(str1);
    return (mod_env);
}