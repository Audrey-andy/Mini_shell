/*
** Universite d'Artois, 2025
** mysh
** File description:
** Pipe handling for multiple commands
*/

#include "include/mysh.h"

extern char **g_current_cmds;
extern int g_cmds_freed;
extern int g_exiting;

// Exécute une série de commandes avec des pipes
void execute_pipeline(char **cmds, int nb_cmds, char **env, list_t *mod_env, data *d)
{
    if (nb_cmds == 1) {
        write(1, "ERROR: execute_pipeline should NOT be called for single command!\n", 66);
        return;
    }
    int pipes[nb_cmds - 1][2];
    pid_t pids[nb_cmds];
    int i;
    // Crée tous les pipes
    for (i = 0; i < nb_cmds - 1; i++) {
        if (pipe(pipes[i]) == -1) {
            perror("pipe");
            return;
        }
    }
    // Fork pour chaque commande
    for (i = 0; i < nb_cmds; i++) {
        pids[i] = fork();
        if (pids[i] == -1) {
            perror("fork");
            return;
        }
        if (pids[i] == 0) {
            restore_signals();
            // Redirige stdin depuis le pipe précédent
            if (i > 0) {
                dup2(pipes[i - 1][0], STDIN_FILENO);
            }
            // Redirige stdout vers le pipe suivant
            if (i < nb_cmds - 1) {
                dup2(pipes[i][1], STDOUT_FILENO);
            }
            // Ferme tous les pipes
            for (int j = 0; j < nb_cmds - 1; j++) {
                close(pipes[j][0]);
                close(pipes[j][1]);
            }
            if (simple_redirection(cmds[i], env, d, mod_env) == 1) {
                exit(0);
            }
            char *expanded_cmd = expand_variables(cmds[i], d);
            char **args = decompose(expanded_cmd, " \t\n");
            free(expanded_cmd); 
            if (args[0] == NULL)
                exit(0);
            args = expand_wildcards(args);
            if (is_builtin(args[0]) == 1) {
                execute_builtins(args, &mod_env, d);
                exit(d->last_status);
            } else {
                get_binary_path(args, env, d);
                if (args[0] != NULL)
                    execve(args[0], args, env);
                exit(127);
            }
        }
    }
    // Ferme les pipes dans le parent
    for (i = 0; i < nb_cmds - 1; i++) {
        close(pipes[i][0]);
        close(pipes[i][1]);
    }
    // Attend tous les processus
    for (i = 0; i < nb_cmds; i++) {
        int wstatus;
        g_current_child = pids[i];
        g_in_command = 1;
        waitpid(pids[i], &wstatus, WUNTRACED);
        if (i == nb_cmds - 1) {
            if (WIFEXITED(wstatus)) {
                d->last_status = WEXITSTATUS(wstatus);
            } else if (WIFSIGNALED(wstatus)) {
                d->last_status = -1;
            }
        }
    }
    g_in_command = 0;
    g_current_child = 0;
}

// Gère les pipelines de commandes
int pipeline(char *splited, char **env, list_t *mod_env, data *d)
{
    char **cmds = NULL;
    int nb_cmds = 0;
    cmds = split_pipe(splited, "|");
    g_current_cmds = cmds;

    for (int i = 0; cmds[i]; i++) {
        char *old = cmds[i];
        cmds[i] = clean(cmds[i]);
        if (cmds[i] != old) {
            free(old);  
        }
        nb_cmds++;
    }
    if (nb_cmds == 0) {
        free(cmds);
        g_current_cmds = NULL;
        return (0);
    }
    if (nb_cmds == 1) {
        if (simple_redirection(splited, env, d, mod_env) == 1) {
            return (1);
        }
        data_analysis(cmds, mod_env, splited, env, d);
    } 
    else {
        execute_pipeline(cmds, nb_cmds, env, mod_env, d);
    }
    if (!g_exiting) {  
        for (int i = 0; i < nb_cmds; i++)
            free(cmds[i]);
        free(cmds);
        g_current_cmds = NULL;
    }
    return (0);
}