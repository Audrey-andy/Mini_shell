/*
** Universite d'Artois, 2025
** mysh
** File description:
** print the pwd
*/

#include "../include/mysh.h"

// Récupère le répertoire courant
char *my_pwd(void)
{
    char *pwd = NULL;

    pwd = getcwd(pwd, 0);
    return (pwd);
}
