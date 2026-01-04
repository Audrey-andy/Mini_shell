/*
** Universite d'Artois, 2025
** mysh
** File description:
** functions for builtins
*/

#include "../include/mysh.h"

extern int g_exiting;
extern char **g_current_command;

// Vérifie si la commande est un builtin
int is_builtin(char *input)
{
    char *builtins[] = {"cd", "pwd", "exit", "setenv", "unsetenv", "env", "status", "myjobs", "myfg", "mybg", "set", "unset", NULL};

    if (input == NULL)
        return (0);
    for (int i = 0; builtins[i]; i++) {
        if (my_strcmp(builtins[i], input) == 0)
            return (1);
    }
    return (0);
}

// Exécute les commandes builtin
void execute_builtins(char **command, list_t **mod_env, data *d)
{   
    if (my_strcmp(command[0], "exit") == 0) {
        write(1, "exit\n", 5);
        g_exiting = 1;
        free_array(command);
        g_current_command = NULL;
        job_t *current = d->jobs;
        while (current) {
            job_t *next = current->next;
            free(current->command);
            free(current);
            current = next;
        }
        cleanup_shared_env(d);
        free_list(*mod_env);
        if (d->last_cmd != NULL)
            free(d->last_cmd);
        free(d);
        exit(0);

    }

    if (my_strcmp(command[0], "status") == 0) {
        status_builtin(d);
        return;  
    }

    if (d->last_cmd != NULL)
        free(d->last_cmd);
    d->last_cmd = my_strdup(command[0]);

    if (my_strcmp(command[0], "myjobs") == 0) {
        myjobs_builtin(d);
        d->last_status = 0;
    }
    if (my_strcmp(command[0], "mybg") == 0) {
        mybg_builtin(command, d);
        d->last_status = 0;
    }

    if (my_strcmp(command[0], "myfg") == 0) {
        myfg_builtin(command, d);
        d->last_status = 0;
    }
    if (my_strcmp(command[0], "pwd") == 0) {
        my_putstr(get_var("PWD", *mod_env), 1);
        write(1, "\n", 1);
        d->last_status = 0;  
    }
    if (my_strcmp(command[0], "setenv") == 0) {
        *mod_env = my_setenv(command, *mod_env);
        d->last_status = 0;  
    }
    if (my_strcmp(command[0], "unsetenv") == 0) {
        *mod_env = my_unsetenv(command, *mod_env);
        d->last_status = 0;  
    }
    if (my_strcmp(command[0], "cd") == 0) {
        list_t *result = cd_builtin(command, *mod_env, d);
        if (result != NULL) {
            *mod_env = result;
            d->last_status = 0;  
        } else {
            d->last_status = 1;  
        }
    }
    if (my_strcmp(command[0], "env") == 0) {
        print_list(*mod_env);
        d->last_status = 0;  
    }
    if (my_strcmp(command[0], "set") == 0) {
        set_builtin(command, d);
        d->last_status = 0;
    }
    if (my_strcmp(command[0], "unset") == 0) {
        unset_builtin(command, d);
        d->last_status = 0;
    }
    if (my_strcmp(command[0], "setenv") == 0) {
        setenv_builtin_new(command, d);
        d->last_status = 0;
    }
    if (my_strcmp(command[0], "unsetenv") == 0) {
        unsetenv_builtin_new(command, d);
        d->last_status = 0;
    }
}