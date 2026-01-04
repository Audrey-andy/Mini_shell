/*
** Universite d'Artois, 2025
** mysh
** File description:
** unsetenv
*/

#include "../include/mysh.h"

// Supprime une variable de l'environnement
list_t *complete_unset(char **cmd, list_t *mod_env)
{
    list_t *tmp = NULL;
    list_t *ptr = mod_env;

    if (my_strncmp(cmd[1], mod_env->str, my_strlen(cmd[1])) == 0) {
        tmp = mod_env;
        mod_env = mod_env->next;
        free(tmp);
    } else {
        while (ptr->next != NULL) {
            if (my_strncmp(cmd[1], ptr->next->str, my_strlen(cmd[1])) == 0) {
                tmp = ptr->next;
                ptr->next = tmp->next;
                free(tmp);
                break;
            }
            ptr = ptr->next;
        }
    }
    return (mod_env);
}

// Gère la commande unsetenv
list_t *my_unsetenv(char **command, list_t *mod_env)
{
    int nb_args = count_args(command);

    switch (nb_args) {
    case 1:
        write(2, "unsetenv: Too few arguments.\n", 30);
        break;
    default:
        mod_env = complete_unset(command, mod_env);
        break;
    }
    return (mod_env);
}
