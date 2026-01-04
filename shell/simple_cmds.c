/*
** Universite d'Artois, 2025
** mysh
** File description:
** execute ls, make, clear etc.
*/

#include "../include/mysh.h"

// Exécute une commande en premier plan
int execute(char **command, char **env, data *d)
{
    pid_t child_pid;
    int wstatus;
    child_pid = fork();

    if (child_pid == -1) {
        perror("fork()");
        return (1);
    }

    if (child_pid == 0) {
        
        restore_signals();
        execve(command[0], command, env);
        exit(127);
    } else {
        
        g_current_child = child_pid;
        g_in_command = 1;

        waitpid(child_pid, &wstatus, WUNTRACED);
        
        g_in_command = 0;
        g_current_child = 0;
        if (d != NULL && command[0] != NULL) {
            if (d->last_cmd != NULL)
                free(d->last_cmd);
            d->last_cmd = my_strdup(command[0]);
            d->last_pid = child_pid;
            if (WIFEXITED(wstatus)) {
                d->last_status = WEXITSTATUS(wstatus);
            } else if (WIFSIGNALED(wstatus)) {
                d->last_status = -1;
            } else if (WIFSTOPPED(wstatus)) {
                d->last_status = -1;
                add_job(d, child_pid, command[0], 1);
                my_putstr("La commande ", 1);
                my_putstr(command[0], 1);
                write(1, " devient le job ", 17);
                char id_str[12];
                int i = 0, num = d->next_job_id - 1;
                if (num == 0) {
                    id_str[i++] = '0';
                } else {
                    char temp_str[12];
                    int j = 0;
                    while (num > 0) {
                        temp_str[j++] = (num % 10) + '0';
                        num /= 10;
                    }
                    while (j > 0) {
                        id_str[i++] = temp_str[--j];
                    }
                }
                id_str[i] = '\0';
                my_putstr(id_str, 1);
                write(1, " et est Stoppé\n", 16);
                return (1);
            }
        }
        signal_handling(wstatus);
        if (!WIFEXITED(wstatus) && !WIFSIGNALED(wstatus)) {
            kill(child_pid, SIGTERM);
        }
    }
    if (d != NULL)
        return (d->last_status);
    return (0);
}

// Exécute une commande en arrière-plan
int execute_background(char **command, char **env, data *d)
{
    pid_t child_pid;
    child_pid = fork();
    if (child_pid == -1) {
        perror("fork()");
        return (1);
    }
    if (child_pid == 0) {
        setpgid(0, 0);
        restore_signals();
        int fd = open("/dev/null", O_RDONLY);
        if (fd != -1) {
            dup2(fd, STDIN_FILENO);
            close(fd);
        }
        execve(command[0], command, env);
        exit(127);
    } else {
        
        add_job(d, child_pid, command[0], 0);
        if (d != NULL && command[0] != NULL) {
            if (d->last_cmd != NULL)
                free(d->last_cmd);
            d->last_cmd = my_strdup(command[0]);
            d->last_pid = child_pid;
            d->last_status = 0;
        }
    }
    return (0);
}