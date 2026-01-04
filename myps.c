/*
** Universite d'Artois, 2025
** mysh
** File description:
** myps - equivalent to ps aux with colors
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/types.h>
#include <unistd.h>
#include <pwd.h>
#include <ctype.h>

// Codes couleur selon l'état
#define COLOR_RESET   "\033[0m"
#define COLOR_GREEN   "\033[1;32m"  // Running
#define COLOR_YELLOW  "\033[1;33m"  // Sleeping
#define COLOR_RED     "\033[1;31m"   // Zombie
#define COLOR_BLUE    "\033[1;34m"   // Stopped
#define COLOR_CYAN    "\033[1;36m"   // Other

typedef struct process_info {
    int pid;
    char user[32];
    float cpu;
    float mem;
    int vsz;
    int rss;
    char tty[16];
    char stat[8];
    char start[16];
    char time[16];
    char command[256];
} process_info_t;

// Retourne la couleur selon l'état du processus
char *get_color_for_state(char state)
{
    switch (state) {
    case 'R':
        return COLOR_GREEN;   
    case 'S':
    case 'D':
        return COLOR_YELLOW;  
    case 'Z':
        return COLOR_RED;     
    case 'T':
    case 't':
        return COLOR_BLUE;    
    default:
        return COLOR_CYAN;    
    }
}

// Vérifie si une chaîne est un nombre
int is_number(char *str)
{
    if (!str || !*str)
        return 0;
    
    while (*str) {
        if (!isdigit(*str))
            return 0;
        str++;
    }
    return 1;
}

// Lit les statistiques d'un processus
void read_process_stat(int pid, process_info_t *info)
{
    char path[256];
    FILE *fp;
    char stat;
    unsigned long utime, stime;
    long rss;
    
    snprintf(path, sizeof(path), "/proc/%d/stat", pid);
    fp = fopen(path, "r");
    
    if (fp == NULL)
        return;
    
    fscanf(fp, "%*d %s %c %*d %*d %*d %*d %*d %*u %*u %*u %*u %*u %lu %lu %*d %*d %*d %*d %*d %*d %*u %*u %ld",
           info->command, &stat, &utime, &stime, &rss);
    
    info->stat[0] = stat;
    info->stat[1] = '\0';
    
    // Retire les parenthèses du nom
    if (info->command[0] == '(') {
        int len = strlen(info->command);
        if (info->command[len - 1] == ')') {
            info->command[len - 1] = '\0';
            memmove(info->command, info->command + 1, len - 1);
        }
    }
    
    info->rss = (int)(rss * getpagesize() / 1024);
    info->cpu = 0.0;
    info->mem = 0.0;
    
    fclose(fp);
}

// Lit le propriétaire du processus
void read_process_status(int pid, process_info_t *info)
{
    char path[256];
    FILE *fp;
    char line[256];
    uid_t uid = 0;
    
    snprintf(path, sizeof(path), "/proc/%d/status", pid);
    fp = fopen(path, "r");
    
    if (fp == NULL)
        return;
    
    while (fgets(line, sizeof(line), fp)) {
        if (strncmp(line, "Uid:", 4) == 0) {
            sscanf(line, "Uid:\t%d", &uid);
            break;
        }
    }
    
    fclose(fp);
    
    struct passwd *pw = getpwuid(uid);
    if (pw != NULL) {
        strncpy(info->user, pw->pw_name, sizeof(info->user) - 1);
        info->user[sizeof(info->user) - 1] = '\0';
    } else {
        snprintf(info->user, sizeof(info->user), "%d", uid);
    }
}

// Lit la ligne de commande du processus
void read_process_cmdline(int pid, process_info_t *info)
{
    char path[256];
    FILE *fp;
    char cmdline[256];
    int len;
    
    snprintf(path, sizeof(path), "/proc/%d/cmdline", pid);
    fp = fopen(path, "r");
    
    if (fp == NULL)
        return;
    
    len = fread(cmdline, 1, sizeof(cmdline) - 1, fp);
    if (len > 0) {
        cmdline[len] = '\0';
        
        for (int i = 0; i < len; i++) {
            if (cmdline[i] == '\0')
                cmdline[i] = ' ';
        }
        
        if (cmdline[0] != ' ' && cmdline[0] != '\0') {
            strncpy(info->command, cmdline, sizeof(info->command) - 1);
            info->command[sizeof(info->command) - 1] = '\0';
        }
    }
    
    fclose(fp);
}

// Récupère toutes les infos d'un processus
void get_process_info(int pid, process_info_t *info)
{
    info->pid = pid;
    strcpy(info->tty, "?");
    strcpy(info->start, "?");
    strcpy(info->time, "0:00");
    info->vsz = 0;
    
    read_process_stat(pid, info);
    read_process_status(pid, info);
    read_process_cmdline(pid, info);
}

// Affiche l'en-tête
void print_header(void)
{
    printf("USER       PID  %%CPU %%MEM    VSZ   RSS TTY      STAT START   TIME COMMAND\n");
}

// Affiche un processus
void print_process(process_info_t *info)
{
    char *color = get_color_for_state(info->stat[0]);
    
    printf("%-10s %5d %4.1f %4.1f %6d %5d %-8s %s%-4s%s %-7s %5s %s\n",
           info->user,
           info->pid,
           info->cpu,
           info->mem,
           info->vsz,
           info->rss,
           info->tty,
           color,
           info->stat,
           COLOR_RESET,
           info->start,
           info->time,
           info->command);
}

int main(void)
{
    DIR *proc_dir;
    struct dirent *entry;
    process_info_t info;
    
    proc_dir = opendir("/proc");
    if (proc_dir == NULL) {
        perror("opendir /proc");
        return 1;
    }
    
    print_header();
    
    while ((entry = readdir(proc_dir)) != NULL) {
        if (is_number(entry->d_name)) {
            int pid = atoi(entry->d_name);
            get_process_info(pid, &info);
            print_process(&info);
        }
    }
    
    closedir(proc_dir);
    return 0;
}