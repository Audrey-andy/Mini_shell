/*
** Universite d'Artois, 2025
** mysh
** File description:
** put a character
*/

#include "../include/mysh.h"

void my_putchar(char c)
{
    write(1, &c, 1);
}
