/*
** Universite d'Artois, 2025
** mysh
** File description:
** main function
*/

#include "include/mysh.h"

char **g_current_splited = NULL;
char **g_current_cmds = NULL; 
int g_cmds_freed = 0;
int g_exiting = 0;
char **g_current_command = NULL;

// Vérifie si Ctrl+D a été pressé
static int check_ctrl_d(ssize_t nb)
{
   return nb == -1;
}

void cleanup_on_exit(void)
{
    if (g_current_splited)
        free_array(g_current_splited);
    if (g_current_cmds)
        free_array(g_current_cmds);
    if (g_exiting && g_current_command)  
        free_array(g_current_command);
}

// Analyse et exécute une commande
void data_analysis(char **command, list_t *mod_env, char *line, char **env, data *d)
{
    char **expanded;
    int is_background = 0;
    char *expanded_line;
    
    expanded_line = expand_variables(line, d);
    
    if (has_background_char(expanded_line)) {
        is_background = 1;
        expanded_line = remove_background_char(expanded_line);
    }
    
    command = decompose(expanded_line, " \n\t");
    free(expanded_line);
    
    if (command[0] == NULL) {
        free(command);
        return;
    }
    
    // Expansion ~ et wildcards
    for (int i = 0; command[i]; i++) {
        if (command[i][0] == '~') {
            char *home = getenv("HOME");
            if (home) {
                if (command[i][1] == '\0') {
                    free(command[i]);
                    command[i] = my_strdup(home);
                } else if (command[i][1] == '/') {
                    char *new_path = malloc(my_strlen(home) + my_strlen(command[i]));
                    new_path[0] = '\0';
                    my_strcat(new_path, home);
                    my_strcat(new_path, &command[i][1]);
                    free(command[i]);
                    command[i] = new_path;
                }
            }
        }
    }
    
    expanded = expand_wildcards(command);
    
    // NE PAS libérer command ici si expand_wildcards retourne le même pointeur
    if (expanded != command) {
        free_array(command);
    }
    
    command = expanded;
    
    if (is_builtin(command[0]) == 1) {
        execute_builtins(command, &mod_env, d);
    } else {
        get_binary_path(command, env, d);
        
        if (is_background) {
            execute_background(command, env, d);
        } else {
            execute(command, env, d);
        }
    }
    
    free_array(command);
}

// Boucle principale du shell
void my_shell(char *line, size_t line_len, char **env)
{
    char **splited = NULL;
    ssize_t nb = 0;
    list_t *mod_env = create_list();
    data *d = malloc(sizeof(*d));
    
    d->last_status = 0;
    d->last_pid = 0;
    d->last_cmd = NULL;
    d->jobs = NULL;
    d->next_job_id = 1;
    d->local_vars = NULL;
    
    if (init_shared_env(d) == -1) {
        write(2, "Failed to initialize shared environment\n", 40);
        goto cleanup;
        //exit(1);
    }

    // Premier shell : initialise l'environnement partagé
    if (d->shared_env->nb_shells == 1) {
    
        for (int i = 0; env[i]; i++) {
            char *eq = env[i];
            while (*eq && *eq != '=')
                eq++;
            
            if (*eq == '=') {
                int name_len = eq - env[i];
                char *name = malloc(name_len + 1);
                char *value;
                
                for (int j = 0; j < name_len; j++)
                    name[j] = env[i][j];
                name[name_len] = '\0';
                
                value = eq + 1;
                
                set_shared_var(d, name, value);
                free(name);
            }
        }
    }
    // Ajoute le répertoire courant au PATH
    char *current_path = get_shared_var(d, "PATH");
    if (current_path) {
        char cwd[4096];
        if (getcwd(cwd, sizeof(cwd)) != NULL) {
            int has_cwd = 0;
            char *found = my_strstr(current_path, cwd);
            if (found != NULL)
                has_cwd = 1;
            
            if (!has_cwd) {
                int len = my_strlen(current_path) + my_strlen(cwd) + 2;
                char *new_path = malloc(len);
                new_path[0] = '\0';
                my_strcat(new_path, current_path);
                my_strcat(new_path, ":");
                my_strcat(new_path, cwd);
                set_shared_var(d, "PATH", new_path);
                free(new_path);
            }
        }
        
        free(current_path);
    }

    mod_env = my_env(env);
    setup_signals();
    
    atexit(cleanup_on_exit);

    while (1) {
        check_background_jobs(d);
        
        g_in_command = 0;
        my_putstr("$> ", 1);
        nb = getline(&line, &line_len, stdin);
        if (check_ctrl_d(nb)) 
        {
            write(1, "exit\n", 5);
            break;
        }
            
        line[nb] = '\0';
        splited = split_cmd(line, ";");
        g_current_splited = splited;
        for (int i = 0; splited[i]; i++) {
            if (handle_conditional(splited[i], env, mod_env, d) == 0) {
                pipeline(splited[i], env, mod_env, d);
            }
        }
        free_array(splited);
        g_current_splited = NULL;
        splited = NULL;
    }
    local_var_t *tmp;
    while (d->local_vars) {
        tmp = d->local_vars;
        d->local_vars = d->local_vars->next;
        free(tmp->name);
        free(tmp->value);
        free(tmp);
    }
cleanup: 
    if(splited) {
        free(splited);
    }
    if (d) {
        if (d->last_cmd)
            free(d->last_cmd);
        cleanup_shared_env(d);
        free(d);
    }
    if (line != NULL)
        free(line);
    if (mod_env != NULL) {
        free_list(mod_env);
    } 
    
}

int main(int ac, char **av __attribute__((unused)), char **env)
{
    char *line = NULL;
    size_t line_len = 2048;

    if (ac != 1 || env[0] == NULL)
        return (84);
    else
        my_shell(line, line_len, env);
    return (0);
}