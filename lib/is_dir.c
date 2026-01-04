/*
** Universite d'Artois, 2025
** mysh
** File description:
** Utils
*/

#include "../include/mysh.h"

// Vérifie si le chemin est un fichier régulier
int is_dir(char *name)
{
    struct stat path;

    stat(name, &path);

    return (S_ISREG(path.st_mode));
}
