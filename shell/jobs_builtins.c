/*
** Universite d'Artois, 2025
** mysh
** File description:
** jobs builtins commands
*/

#include "../include/mysh.h"

// Affiche les jobs en arrière-plan
void myjobs_builtin(data *d)
{
    if (d->jobs == NULL) {
        write(1, "No background jobs.\n", 20);
        return;
    }
    print_jobs(d);
}

// Ramène un job en premier plan
void myfg_builtin(char **command, data *d)
{
    job_t *job;
    int job_id;
    int wstatus;
    
    if (command[1] == NULL) {
        job = get_last_job(d);
        if (job == NULL) {
            write(2, "myfg: no current job\n", 21);
            return;
        }
    } else {
        job_id = 0;
        for (int i = 0; command[1][i]; i++) {
            if (command[1][i] >= '0' && command[1][i] <= '9')
                job_id = job_id * 10 + (command[1][i] - '0');
            else {
                write(2, "myfg: invalid job id\n", 21);
                return;
            }
        }
        
        job = get_job_by_id(d, job_id);
        if (job == NULL) {
            write(2, "myfg: job not found\n", 20);
            return;
        }
    }
    
    my_putstr(job->command, 1);
    write(1, "\n", 1);
    
    // Si le job était stoppé, le redémarre
    if (job->status == 1) {
        job->status = 0;
        kill(job->pid, SIGCONT);
    }
    
    g_current_child = job->pid;
    g_in_command = 1;
    
    waitpid(job->pid, &wstatus, WUNTRACED);
    
    g_in_command = 0;
    g_current_child = 0;
    
    if (WIFSTOPPED(wstatus)) {
        // Le job a été stoppé (Ctrl-Z)
        job->status = 1;
        write(1, "\n", 1);
    } else if (WIFEXITED(wstatus) || WIFSIGNALED(wstatus)) {
        // Le job est terminé
        remove_job(d, job->job_id);
        if (WIFEXITED(wstatus))
            d->last_status = WEXITSTATUS(wstatus);
        else
            d->last_status = -1;
    }
}

// Relance un job en arrière-plan
void mybg_builtin(char **command, data *d)
{
    job_t *job;
    int job_id;
    if (command[1] == NULL) {
        job = get_last_job(d);
        if (job == NULL) {
            write(2, "mybg: no current job\n", 21);
            return;
        }
    } else {
        job_id = 0;
        for (int i = 0; command[1][i]; i++) {
            if (command[1][i] >= '0' && command[1][i] <= '9')
                job_id = job_id * 10 + (command[1][i] - '0');
            else {
                write(2, "mybg: invalid job id\n", 21);
                return;
            }
        }
        job = get_job_by_id(d, job_id);
        if (job == NULL) {
            write(2, "mybg: job not found\n", 20);
            return;
        }
    }
    if (job->status == 0) {
        write(2, "mybg: job already in background\n", 33);
        return;
    }
    job->status = 0;  
    kill(job->pid, SIGCONT);
    my_putstr(job->command, 1);
    write(1, " en arrière-plan\n", 18);
}