/*
** Universite d'Artois, 2025
** mysh
** File description:
** Needed functions
*/

#include "../include/mysh.h"

// Libère la mémoire de la liste
void free_list(list_t *list)
{
    list_t *ptr = list;

    while (list != NULL) {
        ptr = list;
        list = list->next;
        free(ptr->str);
        free(ptr);
        ptr = NULL;
    }
}

// Affiche le contenu de la liste
void print_list(list_t *list)
{
    list_t *tmp = list;
    while (tmp != NULL) {
        my_putstr(tmp->str, 1);
        write(1, "\n", 1);
        tmp = tmp->next;
    }
}
