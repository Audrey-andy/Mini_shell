/*
** Universite d'Artois, 2025
** mysh
** File description:
** local variables management
*/

#include "../include/mysh.h"

// Crée une nouvelle variable locale
local_var_t *create_local_var(char *name, char *value)
{
    local_var_t *var = malloc(sizeof(local_var_t));

    if (!var)
        return (NULL);

    var->name = my_strdup(name);
    var->value = my_strdup(value);
    var->next = NULL;

    return (var);
}

// Ajoute ou met à jour une variable locale
void add_local_var(data *d, char *name, char *value)
{
    local_var_t *temp = d->local_vars;
    local_var_t *new_var;

    while (temp != NULL) {
        if (my_strcmp(temp->name, name) == 0) {
            free(temp->value);
            temp->value = my_strdup(value);
            return;
        }
        temp = temp->next;
    }

    new_var = create_local_var(name, value);
    if (!new_var)
        return;

    new_var->next = d->local_vars;
    d->local_vars = new_var;
}

// Récupère la valeur d'une variable locale
char *get_local_var(data *d, char *name)
{
    local_var_t *temp = d->local_vars;

    while (temp != NULL) {
        if (my_strcmp(temp->name, name) == 0)
            return (temp->value);
        temp = temp->next;
    }
    
    return (NULL);
}

// Supprime une variable locale
void remove_local_var(data *d, char *name)
{
    local_var_t *temp = d->local_vars;
    local_var_t *prev = NULL;

    while (temp != NULL) {
        if (my_strcmp(temp->name, name) == 0) {
            if (prev == NULL) {
                d->local_vars = temp->next;
            } else {
                prev->next = temp->next;
            }
            free(temp->name);
            free(temp->value);
            free(temp);
            return;
        }
        prev = temp;
        temp = temp->next;
    }
}

// Affiche toutes les variables locales
void print_local_vars(data *d)
{
    local_var_t *temp = d->local_vars;

    if (temp == NULL) {
        write(1, "No local variables.\n", 20);
        return;
    }
    
    while (temp != NULL) {
        my_putstr(temp->name, 1);
        write(1, "=", 1);
        my_putstr(temp->value, 1);
        write(1, "\n", 1);
        temp = temp->next;
    }
}