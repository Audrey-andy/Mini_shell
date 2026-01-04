/*
** Universite d'Artois, 2025
** mysh
** File description:
** wildcards expansion
*/

#include "../include/mysh.h"

// Vérifie si une chaîne contient un wildcard
int has_wildcard(char *str)
{
    int i = 0;
    int escaped = 0;
    
    if (str == NULL)
        return (0);
    
    for (i = 0; str[i]; i++) {
        if (str[i] == '\\' && !escaped) {
            escaped = 1;
            continue;
        }
        if (!escaped && (str[i] == '*' || str[i] == '?' || str[i] == '['))
            return (1);
        escaped = 0;
    }
    return (0);
}

// Retire les caractères d'échappement
char *remove_escape(char *str)
{
    char *result = malloc(sizeof(char) * (my_strlen(str) + 1));
    int i = 0, j = 0;
    int escaped = 0;
    
    while (str[i]) {
        if (str[i] == '\\' && !escaped) {
            escaped = 1;
            i++;
            continue;
        }
        result[j++] = str[i++];
        escaped = 0;
    }
    result[j] = '\0';
    return (result);
}

// Vérifie si un caractère correspond à un charset [...]
int match_charset(char *pattern, char c, int *pos)
{
    int negate = 0;
    int match = 0;
    int i = *pos + 1; 
    
    if (pattern[i] == '^' || pattern[i] == '!') {  
        negate = 1;
        i++;
    }
    
    if (pattern[i] == ']') {
        if (c == ']')
            match = 1;
        i++;
    }
    
    while (pattern[i] && pattern[i] != ']') {
        if (pattern[i + 1] == '-' && pattern[i + 2] != ']' && pattern[i + 2] != '\0') {
            if (c >= pattern[i] && c <= pattern[i + 2])
                match = 1;
            i += 3;
        } else {
            if (c == pattern[i])
                match = 1;
            i++;
        }
    }
    
    *pos = i;  
    
    if (negate)
        return (!match);
    return (match);
}

// Vérifie si une chaîne correspond à un pattern
int match_pattern(char *pattern, char *str)
{
    int p = 0, s = 0;
    int star_p = -1, star_s = -1;
    
    while (str[s]) {
        if (pattern[p] == '*') {
            star_p = p++;
            star_s = s;
        } else if (pattern[p] == '?') {
            p++;
            s++;
        } else if (pattern[p] == '[') {
            if (match_charset(pattern, str[s], &p)) {
                p++;  
                s++;
            } else if (star_p != -1) {
                p = star_p + 1;
                s = ++star_s;
            } else {
                return (0);
            }
        } else if (pattern[p] == str[s]) {
            p++;
            s++;
        } else if (star_p != -1) {
            p = star_p + 1;
            s = ++star_s;
        } else {
            return (0);
        }
    }
    
    while (pattern[p] == '*')
        p++;
    
    return (pattern[p] == '\0');
}

// Compte les fichiers correspondant au pattern
int count_matches(char *pattern)
{
    DIR *dir;
    struct dirent *entry;
    int count = 0;
    char *dir_path = ".";
    char *filename_pattern = pattern;
    
    // Vérifie si le pattern contient un chemin
    for (int i = my_strlen(pattern) - 1; i >= 0; i--) {
        if (pattern[i] == '/') {
            dir_path = malloc(sizeof(char) * (i + 2));
            my_strncpy(dir_path, pattern, i + 1);
            dir_path[i + 1] = '\0';
            filename_pattern = &pattern[i + 1];
            break;
        }
    }
    
    dir = opendir(dir_path);
    if (dir == NULL)
        return (0);
    
    while ((entry = readdir(dir)) != NULL) {
        
        if (filename_pattern[0] != '.' && entry->d_name[0] == '.')
            continue;
        
        if (match_pattern(filename_pattern, entry->d_name))
            count++;
    }
    
    closedir(dir);
    if (my_strcmp(dir_path, ".") != 0 && dir_path != pattern)
        free(dir_path);
    
    return (count);
}

// Récupère les fichiers correspondant au pattern
char **get_matching_files(char *pattern)
{
    DIR *dir;
    struct dirent *entry;
    char **matches;
    int count = 0;
    int i = 0;
    char *dir_path = ".";
    char *filename_pattern = pattern;
    int has_path = 0;
    
    // Vérifie si le pattern contient un chemin
    for (int j = my_strlen(pattern) - 1; j >= 0; j--) {
        if (pattern[j] == '/') {
            dir_path = malloc(sizeof(char) * (j + 2));
            for (int k = 0; k <= j; k++)
                dir_path[k] = pattern[k];
            dir_path[j + 1] = '\0';
            filename_pattern = &pattern[j + 1];
            has_path = 1;
            break;
        }
    }
    
    count = count_matches(pattern);
    if (count == 0) {
        matches = malloc(sizeof(char *) * 2);
        matches[0] = my_strdup(pattern);
        matches[1] = NULL;
        if (has_path)
            free(dir_path);
        return (matches);
    }
    
    matches = malloc(sizeof(char *) * (count + 1));
    dir = opendir(dir_path);
    
    while ((entry = readdir(dir)) != NULL && i < count) {
        if (filename_pattern[0] != '.' && entry->d_name[0] == '.')
            continue;
        
        if (match_pattern(filename_pattern, entry->d_name)) {
            if (has_path) {
                matches[i] = malloc(my_strlen(dir_path) + my_strlen(entry->d_name) + 1);
                matches[i][0] = '\0';
                my_strcat(matches[i], dir_path);
                my_strcat(matches[i], entry->d_name);
            } else {
                matches[i] = my_strdup(entry->d_name);
            }
            i++;
        }
    }
    
    matches[i] = NULL;
    closedir(dir);
    if (has_path)
        free(dir_path);
    
    return (matches);
}

// Compte le total d'arguments après expansion
int count_total_args(char **command)
{
    int total = 0;
    int i = 0;
    
    for (i = 0; command[i]; i++) {
        if (has_wildcard(command[i])) {
            total += count_matches(command[i]);
            if (count_matches(command[i]) == 0)
                total++;
        } else {
            total++;
        }
    }
    return (total);
}

// Expanse les wildcards dans la commande
char **expand_wildcards(char **command)
{
    char **expanded;
    char **matches;
    int total = count_total_args(command);
    int pos = 0;
    int i, j;
    
    if (total == 0)
        return (command);
    
    expanded = malloc(sizeof(char *) * (total + 1));
    
    for (i = 0; command[i]; i++) {
        if (has_wildcard(command[i])) {
            matches = get_matching_files(command[i]);
            for (j = 0; matches[j]; j++) {
                expanded[pos++] = matches[j];
            }
            free(matches);
        } else {
            expanded[pos++] = remove_escape(command[i]);
        }
    }
    
    expanded[pos] = NULL;
    
    
    return (expanded);
}