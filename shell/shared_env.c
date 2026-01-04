/*
** Universite d'Artois, 2025
** mysh
** File description:
** shared environment variables with semaphores
*/

#include "../include/mysh.h"

// Union pour semctl
union semun {
    int val;
    struct semid_ds *buf;
    unsigned short *array;
};

// Initialise l'environnement partagé
int init_shared_env(data *d)
{
    key_t key = ftok("/tmp", 'M');
    int create = 0;
    union semun arg;
    unsigned short values[3];
    
    d->shmid = shmget(key, sizeof(shared_env_t), 0666);
    
    if (d->shmid == -1) {
        d->shmid = shmget(key, sizeof(shared_env_t), IPC_CREAT | 0666);
        if (d->shmid == -1) {
            perror("shmget");
            return (-1);
        }
        create = 1;
    }
    
    d->shared_env = (shared_env_t *)shmat(d->shmid, NULL, 0);
    if (d->shared_env == (void *)-1) {
        perror("shmat");
        return (-1);
    }
    
    d->semid = semget(key, 3, 0666);
    
    if (d->semid == -1) {
        d->semid = semget(key, 3, IPC_CREAT | 0666);
        if (d->semid == -1) {
            perror("semget");
            return (-1);
        }
        
        // Initialise les sémaphores
        values[0] = 1;  // mutex libre
        values[1] = 0;  // pas de lecteurs
        values[2] = 1;  // écriture libre
        
        arg.array = values;
        if (semctl(d->semid, 0, SETALL, arg) == -1) {
            perror("semctl");
            return (-1);
        }
    }
    
    if (create) {
        d->shared_env->nb_shells = 0;
        d->shared_env->nb_vars = 0;
        d->shared_env->data[0] = '\0';
    }
    
    sem_wait_write(d->semid);
    d->shared_env->nb_shells++;
    sem_signal_write(d->semid);
    
    return (0);
}

// Nettoie l'environnement partagé
void cleanup_shared_env(data *d)
{
    struct shmid_ds buf;
    
    if (d->shared_env == NULL)
        return;
    
    sem_wait_write(d->semid);
    d->shared_env->nb_shells--;
    
    // Si c'est le dernier shell, détruit tout
    if (d->shared_env->nb_shells == 0) {
        sem_signal_write(d->semid);
        
        shmdt(d->shared_env);
        
        shmctl(d->shmid, IPC_RMID, &buf);
        
        semctl(d->semid, 0, IPC_RMID);
    } else {
        sem_signal_write(d->semid);
        shmdt(d->shared_env);
    }
}

// Définit une variable partagée
void set_shared_var(data *d, char *name, char *value)
{
    char *ptr = d->shared_env->data;
    int name_len = my_strlen(name);
    int found = 0;
    int i;
    
    sem_wait_write(d->semid);
    
    // Cherche si la variable existe
    for (i = 0; i < d->shared_env->nb_vars; i++) {
        int len = my_strlen(ptr);
        char *eq = ptr;
        
        while (*eq && *eq != '=')
            eq++;
        
        if (*eq == '=' && my_strncmp(ptr, name, name_len) == 0 && 
            ptr[name_len] == '=') {
            char *rest = ptr + len + 1;
            int rest_len = my_strlen(rest);
            
            my_strcpy(ptr, name);
            my_strcat(ptr, "=");
            my_strcat(ptr, value);
            ptr[my_strlen(ptr)] = '\0';
            
            if (rest_len > 0) {
                for (int j = 0; j <= rest_len; j++) {
                    ptr[my_strlen(ptr) + 1 + j] = rest[j];
                }
            }
            
            found = 1;
            break;
        }
        
        ptr += len + 1;
    }
    
    if (!found) {
        // Ajoute nouvelle variable
        my_strcpy(ptr, name);
        my_strcat(ptr, "=");
        my_strcat(ptr, value);
        ptr[my_strlen(ptr) + 1] = '\0';
        d->shared_env->nb_vars++;
    }
    
    sem_signal_write(d->semid);
}

// Récupère une variable partagée
char *get_shared_var(data *d, char *name)
{
    char *ptr = d->shared_env->data;
    int name_len = my_strlen(name);
    char *result = NULL;
    
    sem_wait_read(d->semid);
    
    for (int i = 0; i < d->shared_env->nb_vars; i++) {
        int len = my_strlen(ptr);
        
        if (my_strncmp(ptr, name, name_len) == 0 && ptr[name_len] == '=') {
            result = my_strdup(ptr + name_len + 1);
            break;
        }
        
        ptr += len + 1;
    }
    
    sem_signal_read(d->semid);
    
    return (result);
}

// Supprime une variable partagée
void remove_shared_var(data *d, char *name)
{
    char *ptr = d->shared_env->data;
    int name_len = my_strlen(name);
    
    sem_wait_write(d->semid);
    
    for (int i = 0; i < d->shared_env->nb_vars; i++) {
        int len = my_strlen(ptr);
        
        if (my_strncmp(ptr, name, name_len) == 0 && ptr[name_len] == '=') {
            char *next = ptr + len + 1;
            int remaining = 0;
            char *temp = next;
            
            
            for (int j = i + 1; j < d->shared_env->nb_vars; j++) {
                int l = my_strlen(temp);
                remaining += l + 1;
                temp += l + 1;
            }
            
            for (int j = 0; j < remaining; j++) {
                ptr[j] = next[j];
            }
            ptr[remaining] = '\0';
            
            d->shared_env->nb_vars--;
            break;
        }
        
        ptr += len + 1;
    }
    
    sem_signal_write(d->semid);
}

// Affiche toutes les variables partagées
void print_shared_vars(data *d)
{
    char *ptr = d->shared_env->data;
    
    sem_wait_read(d->semid);
    
    if (d->shared_env->nb_vars == 0) {
        write(1, "No shared environment variables.\n", 34);
        sem_signal_read(d->semid);
        return;
    }
    
    for (int i = 0; i < d->shared_env->nb_vars; i++) {
        int len = my_strlen(ptr);
        my_putstr(ptr, 1);
        write(1, "\n", 1);
        ptr += len + 1;
    }
    
    sem_signal_read(d->semid);
}