/*
** Universite d'Artois, 2025
** mysh
** File description:
** jobs management
*/

#include "../include/mysh.h"

job_t *create_job(int job_id, pid_t pid, char *command, int status)
{
    job_t *job = malloc(sizeof(job_t));
    
    if (!job)
        return (NULL);
    
    job->job_id = job_id;
    job->pid = pid;
    job->command = my_strdup(command);
    job->status = status;
    job->next = NULL;
    
    return (job);
}

void add_job(data *d, pid_t pid, char *command, int status)
{
    job_t *new_job;
    job_t *temp;
    
    if (d->jobs == NULL)
        d->next_job_id = 1;
    
    new_job = create_job(d->next_job_id, pid, command, status);
    
    if (!new_job)
        return;
    
    write(1, "[", 1);
    char id_str[12];
    int i = 0, num = new_job->job_id;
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
    write(1, "] ", 2);
    
    i = 0;
    num = pid;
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
    write(1, "\n", 1);
    
    d->next_job_id++;
    
    if (d->jobs == NULL) {
        d->jobs = new_job;
    } else {
        temp = d->jobs;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = new_job;
    }
}

void remove_job(data *d, int job_id)
{

    job_t *temp = d->jobs;
    job_t *prev = NULL;
    
    if (temp == NULL)
        return;
    
    // Si c'est le premier
    if (temp->job_id == job_id) {
        d->jobs = temp->next;
        free(temp->command);
        free(temp);
        
        // Réinitialise si plus de jobs
        if (d->jobs == NULL)
            d->next_job_id = 1;
        return;
    }
    
    while (temp != NULL && temp->job_id != job_id) {
        prev = temp;
        temp = temp->next;
    }
    
    if (temp == NULL)
        return;
    
    prev->next = temp->next;
    free(temp->command);
    free(temp);
    
    if (d->jobs == NULL)
        d->next_job_id = 1;
}

job_t *get_job_by_id(data *d, int job_id)
{
    job_t *temp = d->jobs;
    
    while (temp != NULL) {
        if (temp->job_id == job_id)
            return (temp);
        temp = temp->next;
    }
    return (NULL);
}

job_t *get_last_job(data *d)
{
    job_t *temp = d->jobs;
    job_t *last = NULL;
    
    while (temp != NULL) {
        last = temp;
        temp = temp->next;
    }
    return (last);
}

void check_background_jobs(data *d)
{
    job_t *temp = d->jobs;
    job_t *next;
    int wstatus;
    pid_t result;
    
    while (temp != NULL) {
        next = temp->next;
        
        // Vérifie si le processus est terminé (non-bloquant)
        result = waitpid(temp->pid, &wstatus, WNOHANG);
        
        if (result > 0) {
            my_putstr(temp->command, 1);
            write(1, " (jobs=[", 8);
            
            char id_str[12];
            int i = 0, num = temp->job_id;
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
            
            write(1, "], pid=", 7);
            
            i = 0;
            num = temp->pid;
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
            
            write(1, ") terminée avec status=", 24);
            
            if (WIFEXITED(wstatus)) {
                int status = WEXITSTATUS(wstatus);
                i = 0;
                if (status == 0) {
                    id_str[i++] = '0';
                } else {
                    char temp_str[12];
                    int j = 0;
                    while (status > 0) {
                        temp_str[j++] = (status % 10) + '0';
                        status /= 10;
                    }
                    while (j > 0) {
                        id_str[i++] = temp_str[--j];
                    }
                }
                id_str[i] = '\0';
                my_putstr(id_str, 1);
            } else {
                my_putstr("-1", 1);
            }
            write(1, "\n", 1);
            
            remove_job(d, temp->job_id);
        }
        
        temp = next;
    }
}

void print_jobs(data *d)
{
    job_t *temp = d->jobs;
    
    while (temp != NULL) {
        write(1, "[", 1);
        
        char id_str[12];
        int i = 0, num = temp->job_id;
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
        
        write(1, "] ", 2);
        
        i = 0;
        num = temp->pid;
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
        
        if (temp->status == 0)
            my_putstr(" En cours d'exécution ", 1);
        else
            my_putstr(" Stoppé ", 1);
        
        my_putstr(temp->command, 1);
        write(1, "\n", 1);
        
        temp = temp->next;
    }
}

int has_background_char(char *line)
{
    int len = my_strlen(line);
    int i;
    
    for (i = len - 1; i >= 0; i--) {
        if (line[i] == '&')
            return (1);
        if (line[i] != ' ' && line[i] != '\t' && line[i] != '\n')
            return (0);
    }
    return (0);
}

char *remove_background_char(char *line)
{
    int len = my_strlen(line);
    int i;
    char *new_line;
    
    // Trouve la position du &
    for (i = len - 1; i >= 0; i--) {
        if (line[i] == '&')
            break;
    }
    
    new_line = malloc(sizeof(char) * (i + 1));
    for (int j = 0; j < i; j++)
        new_line[j] = line[j];
    new_line[i] = '\0';
    
    return (new_line);
}