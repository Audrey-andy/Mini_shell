/*
** Universite d'Artois, 2025
** mysh
** File description:
** signal handling
*/

#include "../include/mysh.h"

int signal_handling(int wstatus)
{
    if (WIFSIGNALED(wstatus)) {
        if (WTERMSIG(wstatus) == SIGSEGV)
            my_putstr("Segmentation fault", 2);
        if (WTERMSIG(wstatus) == SIGFPE)
            my_putstr("Floating point exception", 2);
        if (WTERMSIG(wstatus) == SIGINT)
            my_putstr("Interrupted", 2);  
        if (WTERMSIG(wstatus) == SIGTERM)
            my_putstr("Terminated", 2);   
        if (WCOREDUMP(wstatus))
            my_putstr(" (core dumped)", 2);
        write(2, "\n", 1);
    }
    return (0);
}