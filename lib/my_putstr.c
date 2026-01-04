/*
** Universite d'Artois, 2025
** mysh
** File description:
** put a string
*/

#include "../include/mysh.h"

void my_putstr(char *str, int fd)
{
    write(fd, str, my_strlen(str));
}
