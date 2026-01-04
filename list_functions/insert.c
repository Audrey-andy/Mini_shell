/*
** Universite d'Artois, 2025
** mysh
** File description:
** list elements
*/

#include "../include/mysh.h"

// Crée une liste vide
list_t *create_list(void)
{
    list_t *list = NULL;

    return (list);
}

// Insère un élément en fin de liste
list_t *insert_in_tail(char *string, list_t *list)
{
    list_t *new_node = (list_t *)malloc(sizeof(*new_node));
    list_t *temp = list;

    if (!new_node)
        return (NULL);
    new_node->str = string;
    new_node->next = NULL;
    if (temp == NULL)
        list = new_node;
    else {
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = new_node;
    }
    return (list);
}

// Récupère la valeur d'une variable
char *get_var(char *value, list_t *list)
{
    list_t *temp = list;

    if (my_strncmp(value, temp->str, my_strlen(value)) == 0)
        return (&temp->str[my_strlen(value) + 1]);
    while (temp->next != NULL) {
        if (my_strncmp(value, temp->next->str, my_strlen(value)) == 0)
            return (&temp->next->str[my_strlen(value) + 1]);
        temp = temp->next;
    }
    return (NULL);
}

// Met à jour une variable dans l'environnement
list_t *update_env(list_t *mod_env, char *var, char *value)
{
    list_t *temp = mod_env;
    char *ch = malloc(sizeof(char) * (my_strlen(value) + my_strlen(var) + 2));

    ch[0] = '\0';
    ch = my_strcat(ch, var);
    ch = my_strcat(ch, "=");
    ch = my_strcat(ch, value);
    while (temp != NULL) {
        if (my_strncmp(var, temp->str, my_strlen(var)) == 0) {
            free(temp->str);
            temp->str = ch;
            return mod_env;
        }
        temp = temp->next;
    }
    free(ch);
    return (mod_env);
}
