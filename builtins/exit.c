/*
** Universite d'Artois, 2025
** mysh
** File description:
** exit builtin
*/

#include "../include/mysh.h"

// Gère la commande exit du shell
void my_exit_builtin(list_t *mod_env)
{
    write(1, "exit\n", 5);
    free_list(mod_env);
    _exit(0);
}