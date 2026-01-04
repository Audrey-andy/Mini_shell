/*
** Universite d'Artois, 2025
** mysh
** File description:
** myls - equivalent to ls -l with -a and -R options
*/

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <dirent.h>
#include <sys/stat.h>
#include <sys/types.h>
#include <pwd.h>
#include <grp.h>
#include <time.h>
#include <unistd.h>

// Codes couleur ANSI
#define COLOR_RESET   "\033[0m"
#define COLOR_BLUE    "\033[1;34m"  // Répertoires
#define COLOR_GREEN   "\033[1;32m"  // Exécutables
#define COLOR_CYAN    "\033[1;36m"  // Liens symboliques
#define COLOR_YELLOW  "\033[1;33m"  // Devices
#define COLOR_RED     "\033[1;31m"  // Archives
#define COLOR_WHITE   "\033[1;37m"  // Fichiers normaux

typedef struct options {
    int show_hidden;    // -a
    int recursive;      // -R
} options_t;

// Affiche les permissions d'un fichier
void print_permissions(mode_t mode)
{
    printf((S_ISDIR(mode)) ? "d" : "-");
    printf((mode & S_IRUSR) ? "r" : "-");
    printf((mode & S_IWUSR) ? "w" : "-");
    printf((mode & S_IXUSR) ? "x" : "-");
    printf((mode & S_IRGRP) ? "r" : "-");
    printf((mode & S_IWGRP) ? "w" : "-");
    printf((mode & S_IXGRP) ? "x" : "-");
    printf((mode & S_IROTH) ? "r" : "-");
    printf((mode & S_IWOTH) ? "w" : "-");
    printf((mode & S_IXOTH) ? "x" : "-");
}

// Retourne la couleur appropriée selon le type de fichier
char *get_color(mode_t mode)
{
    if (S_ISDIR(mode))
        return COLOR_BLUE;
    if (S_ISLNK(mode))
        return COLOR_CYAN;
    if (S_ISCHR(mode) || S_ISBLK(mode))
        return COLOR_YELLOW;
    if (mode & S_IXUSR)
        return COLOR_GREEN;
    return COLOR_WHITE;
}

// Affiche les informations détaillées d'un fichier
void print_file_info(char *path, char *name, __attribute__((unused)) options_t *opts)
{
    struct stat st;
    struct passwd *pw;
    struct group *gr;
    char time_str[80];
    char full_path[1024];
    
    if (strcmp(path, ".") == 0) {
        snprintf(full_path, sizeof(full_path), "%s", name);
    } else {
        snprintf(full_path, sizeof(full_path), "%s/%s", path, name);
    }
    
    if (lstat(full_path, &st) == -1) {
        perror(full_path);
        return;
    }
    
    print_permissions(st.st_mode);
    
    printf(" %2ld", (long)st.st_nlink);
    
    pw = getpwuid(st.st_uid);
    if (pw != NULL)
        printf(" %-8s", pw->pw_name);
    else
        printf(" %-8d", st.st_uid);
    
    gr = getgrgid(st.st_gid);
    if (gr != NULL)
        printf(" %-8s", gr->gr_name);
    else
        printf(" %-8d", st.st_gid);
    
    printf(" %8ld", (long)st.st_size);
    
    strftime(time_str, sizeof(time_str), "%b %d %H:%M", localtime(&st.st_mtime));
    printf(" %s", time_str);
    
    printf(" %s%s%s", get_color(st.st_mode), name, COLOR_RESET);
    
    if (S_ISLNK(st.st_mode)) {
        char link_target[1024];
        ssize_t len = readlink(full_path, link_target, sizeof(link_target) - 1);
        if (len != -1) {
            link_target[len] = '\0';
            printf(" -> %s", link_target);
        }
    }
    
    printf("\n");
}

// Vérifie si un fichier doit être affiché
int should_show(char *name, options_t *opts)
{
    if (strcmp(name, ".") == 0 || strcmp(name, "..") == 0)
        return 0;
    
    if (!opts->show_hidden && name[0] == '.')
        return 0;
    
    return 1;
}

// Liste le contenu d'un répertoire
void list_directory(char *path, options_t *opts, int depth)
{
    DIR *dir;
    struct dirent *entry;
    struct stat st;
    char full_path[1024];
    
    dir = opendir(path);
    if (dir == NULL) {
        perror(path);
        return;
    }
    
    if (depth > 0 || opts->recursive) {
        printf("\n%s:\n", path);
    }
    
    while ((entry = readdir(dir)) != NULL) {
        if (!should_show(entry->d_name, opts))
            continue;
        
        print_file_info(path, entry->d_name, opts);
    }
    
    // Traitement récursif
    if (opts->recursive) {
        rewinddir(dir);
        
        while ((entry = readdir(dir)) != NULL) {
            if (!should_show(entry->d_name, opts))
                continue;
            
            snprintf(full_path, sizeof(full_path), "%s/%s", path, entry->d_name);
            
            if (lstat(full_path, &st) == 0 && S_ISDIR(st.st_mode)) {
                list_directory(full_path, opts, depth + 1);
            }
        }
    }
    
    closedir(dir);
}

// Parse les options de la ligne de commande
void parse_options(int argc, char **argv, options_t *opts, char ***paths, int *nb_paths)
{
    int i;
    int path_count = 0;
    
    opts->show_hidden = 0;
    opts->recursive = 0;
    
    for (i = 1; i < argc; i++) {
        if (argv[i][0] != '-')
            path_count++;
    }
    
    if (path_count == 0)
        path_count = 1;  
    
    *paths = malloc(sizeof(char *) * (path_count + 1));
    *nb_paths = 0;
    
    for (i = 1; i < argc; i++) {
        if (argv[i][0] == '-') {
            for (int j = 1; argv[i][j]; j++) {
                if (argv[i][j] == 'a')
                    opts->show_hidden = 1;
                else if (argv[i][j] == 'R')
                    opts->recursive = 1;
                else if (argv[i][j] == 'l') {
                    continue;
                } else {
                    fprintf(stderr, "myls: invalid option -- '%c'\n", argv[i][j]);
                    fprintf(stderr, "Usage: myls [-aR] [file...]\n");
                    exit(1);
                }
            }
        } else {
            (*paths)[(*nb_paths)++] = argv[i];
        }
    }
    
    if (*nb_paths == 0) {
        (*paths)[(*nb_paths)++] = ".";
    }
    
    (*paths)[*nb_paths] = NULL;
}

int main(int argc, char **argv)
{
    options_t opts;
    char **paths;
    int nb_paths;
    
    parse_options(argc, argv, &opts, &paths, &nb_paths);
    
    for (int i = 0; i < nb_paths; i++) {
        struct stat st;
        
        if (stat(paths[i], &st) == -1) {
            perror(paths[i]);
            continue;
        }
        
        if (S_ISDIR(st.st_mode)) {
            if (nb_paths > 1)
                printf("%s:\n", paths[i]);
            list_directory(paths[i], &opts, 0);
        } else {
            print_file_info(".", paths[i], &opts);
        }
        
        if (i < nb_paths - 1 && nb_paths > 1)
            printf("\n");
    }
    
    free(paths);
    return 0;
}