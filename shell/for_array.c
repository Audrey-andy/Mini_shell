/*
** Universite d'Artois, 2025
** mysh
** File description:
** functions relatives to array management
*/

#include "../include/mysh.h"

void free_array(char **array)
{
    if (!array)
        return;
    for (int i = 0; array[i] != NULL; i++) {
        free(array[i]);
    }
    free(array);
}
