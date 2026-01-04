/*
** Universite d'Artois, 2025
** mysh
** setenv
** File description:
** setenv
*/

#include "../include/mysh.h"

// Complète l'ajout ou la modification d'une variable
void complete_setenv(char **command, char *value, list_t *mod_env)
{
    list_t *tmp = mod_env;
    int len = 0;
    if (get_var(command[1], tmp) == NULL) {
        value = my_strcat(value, command[1]);
        value = my_strcat(value, "=");
        value = my_strcat(value, command[2]);
        mod_env = insert_in_tail(value, mod_env);
    } else {
        len = my_strlen(command[1]) + 1;
        while (tmp != NULL) {
            if (my_strncmp(tmp->str, command[1], len - 1) == 0) {
                value = my_strcpy(tmp->str + len, command[2]);
                break;
            }
            tmp = tmp->next;
        }
    }
}

// Gère la commande setenv
list_t *my_setenv(char **command, list_t *mod_env)
{
    char *value = NULL;
    int nb_args = count_args(command);
    value = malloc(sizeof(char *) * my_strlen(command[1]) +
        my_strlen(command[2]) + 2);
    switch (nb_args) {
    case 1:
        print_list(mod_env);
        break;
    case 2:
        value = my_strcat(value, command[1]);
        value = my_strcat(value, "=");
        mod_env = insert_in_tail(value, mod_env);
        break;
    case 3:
        complete_setenv(command, value, mod_env);
        break;
    }
    return (mod_env);
}