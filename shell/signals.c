/*
** Universite d'Artois, 2025
** mysh
** File description:
** signal handling for Ctrl-C and Ctrl-Z
*/

#include "../include/mysh.h"

pid_t g_current_child = 0;
int g_in_command = 0;

void sigchld_handler(int sig)
{
    (void)sig;
    pid_t pid;
    int wstatus;
    
    // Récupère tous les processus enfants terminés (non bloquant)
    while ((pid = waitpid(-1, &wstatus, WNOHANG | WUNTRACED)) > 0) {
        // On ne fait rien ici, juste récupérer le processus
        // pour éviter les zombies
        
        // Les jobs seront gérés ailleurs (dans check_background_jobs)
    }
}

void sigint_handler(int sig)
{
    (void)sig;
    
    if (g_in_command && g_current_child > 0) {
        
        kill(g_current_child, SIGINT);
        write(1, "\n", 1);
    } else {
        char response[10];
        int nb;
        
        write(1, "\nVoulez-vous vraiment quitter ? (y/n) : ", 42);
        nb = read(0, response, 10);
        
        if (nb > 0 && (response[0] == 'y' || response[0] == 'Y')) {
            write(1, "\nExit shell\n", 12);
            exit(0);
        } else {
            write(1, "$> ", 3);
        }
    }
}

void sigtstp_handler(int sig)
{
    (void)sig;
    
    if (g_in_command && g_current_child > 0) {
        kill(g_current_child, SIGTSTP);
        write(1, "\n", 1);
        g_in_command = 0;
        g_current_child = 0;
    }
    // Si pas de commande, on ignore (le shell ne se stoppe pas)
}

void setup_signals(void)
{
    struct sigaction sa_int;
    struct sigaction sa_tstp;
    struct sigaction sa_chld;

    // Configuration pour SIGINT (Ctrl-C)
    sa_int.sa_handler = sigint_handler;
    sigemptyset(&sa_int.sa_mask);
    sa_int.sa_flags = SA_RESTART;
    sigaction(SIGINT, &sa_int, NULL);
    
    // Configuration pour SIGTSTP (Ctrl-Z)
    sa_tstp.sa_handler = sigtstp_handler;
    sigemptyset(&sa_tstp.sa_mask);
    sa_tstp.sa_flags = SA_RESTART;
    sigaction(SIGTSTP, &sa_tstp, NULL);

    // Configuration pour SIGCHLD (processus enfant terminé) 
    sa_chld.sa_handler = sigchld_handler;
    sigemptyset(&sa_chld.sa_mask);
    sa_chld.sa_flags = SA_RESTART | SA_NOCLDSTOP;
    sigaction(SIGCHLD, &sa_chld, NULL);
}

void restore_signals(void)
{
    struct sigaction sa_default;
    
    sa_default.sa_handler = SIG_DFL;
    sigemptyset(&sa_default.sa_mask);
    sa_default.sa_flags = 0;
    
    sigaction(SIGINT, &sa_default, NULL);
    sigaction(SIGTSTP, &sa_default, NULL);
}