/*
** Universite d'Artois, 2025
** mysh
** File description:
** semaphores for readers-writers with write priority
*/

#include "../include/mysh.h"

static int nb_readers = 0;
static int waiting_writers = 0;

// Lecteur demande l'accès
void sem_wait_read(int semid)
{
    struct sembuf op;
    // Attend mutex
    op.sem_num = 0;
    op.sem_op = -1;
    op.sem_flg = 0;
    semop(semid, &op, 1);
    while (waiting_writers > 0) {
        // Libère mutex
        op.sem_num = 0;
        op.sem_op = 1;
        semop(semid, &op, 1);
        usleep(1000);
        op.sem_num = 0;
        op.sem_op = -1;
        semop(semid, &op, 1);
    }
    nb_readers++;
    op.sem_num = 0;
    op.sem_op = 1;
    semop(semid, &op, 1);
}

// Lecteur libère l'accès
void sem_signal_read(int semid)
{
    struct sembuf op;
    op.sem_num = 0;
    op.sem_op = -1;
    op.sem_flg = 0;
    semop(semid, &op, 1);
    nb_readers--;
    op.sem_num = 0;
    op.sem_op = 1;
    semop(semid, &op, 1);
}

// Rédacteur demande l'accès
void sem_wait_write(int semid)
{
    struct sembuf op;
    op.sem_num = 0;
    op.sem_op = -1;
    op.sem_flg = 0;
    semop(semid, &op, 1);
    waiting_writers++;
    op.sem_num = 0;
    op.sem_op = 1;
    semop(semid, &op, 1);
    op.sem_num = 0;
    op.sem_op = -1;
    semop(semid, &op, 1);
    while (nb_readers > 0) {
        op.sem_num = 0;
        op.sem_op = 1;
        semop(semid, &op, 1);
        usleep(1000);
        op.sem_num = 0;
        op.sem_op = -1;
        semop(semid, &op, 1);
    }
    waiting_writers--;
    op.sem_num = 2;
    op.sem_op = -1;
    semop(semid, &op, 1);
    op.sem_num = 0;
    op.sem_op = 1;
    semop(semid, &op, 1);
}

// Rédacteur libère l'accès
void sem_signal_write(int semid)
{
    struct sembuf op;
    op.sem_num = 2;
    op.sem_op = 1;
    op.sem_flg = 0;
    semop(semid, &op, 1);
}