/*
** Universite d'Artois, 2025
** mysh
** File description:
** Redirections (>, >>, <, 2>, 2>>, >&, >>&)
*/

#include "include/mysh.h"

// Extrait la commande avant la redirection
char *extract_command_before_redir(char *line, int redir_pos)
{
    char *cmd = malloc(sizeof(char) * (redir_pos + 1));
    int i;
    
    for (i = 0; i < redir_pos && line[i]; i++)
        cmd[i] = line[i];
    cmd[i] = '\0';
    
    while (i > 0 && (cmd[i - 1] == ' ' || cmd[i - 1] == '\t'))
        cmd[--i] = '\0';
    
    return (cmd);
}

// Extrait le nom de fichier après la redirection
char *extract_filename_after_redir(char *line, int start, data *d)
{
    char *fname;
    char *expanded_fname;
    int i = start;
    int j = 0;
    
    // Saute les espaces
    while (line[i] && (line[i] == ' ' || line[i] == '\t'))
        i++;
    
    if (!line[i])
        return (NULL);
    
    int len = 0;
    while (line[i + len] && line[i + len] != ' ' && 
           line[i + len] != '\t' && line[i + len] != '\n')
        len++;
    
    fname = malloc(sizeof(char) * (len + 1));
    for (j = 0; j < len; j++)
        fname[j] = line[i + j];
    fname[j] = '\0';
    expanded_fname = expand_variables(fname, d);
    free(fname);
    return (expanded_fname);
}

// Gère la redirection de sortie standard (> et >>)
int handle_simple_output(char *line, char **env, data *d, int pos, list_t *mod_env)
{
    char *cmd_part;
    char *fname;
    char **tab;
    int append = 0;
    
    if (line[pos + 1] == '>') {
        append = 1;
        fname = extract_filename_after_redir(line, pos + 2, d);
    } else {
        fname = extract_filename_after_redir(line, pos + 1, d);
    }
    
    if (!fname) {
        write(2, "syntax error near redirection\n", 30);
        return (1);
    }
    
    cmd_part = extract_command_before_redir(line, pos);
    tab = decompose(cmd_part, " \t\n");
    free(cmd_part);
    
    if (append)
        d->fd = open(fname, O_WRONLY | O_APPEND | O_CREAT, 0664);
    else
        d->fd = open(fname, O_TRUNC | O_WRONLY | O_CREAT, 0664);
    
    free(fname);
    
    if (d->fd == -1) {
        perror("open");
        free_array(tab);
        return (1);
    }
    
    d->fd_dup = dup(STDOUT_FILENO);
    dup2(d->fd, STDOUT_FILENO);
    
    if (is_builtin(tab[0])) {
        execute_builtins(tab, &mod_env, d);  
    } else {
        get_binary_path(tab, env, d);
        execute(tab, env, d);
    }
    
    dup2(d->fd_dup, STDOUT_FILENO);
    close(d->fd);
    close(d->fd_dup);
    
    free_array(tab);
    return (1);
}

// Gère la redirection d'entrée (<)
int handle_simple_input(char *line, char **env, data *d, int pos, list_t *mod_env)
{
    char *cmd_part;
    char *fname;
    char **tab;
    
    fname = extract_filename_after_redir(line, pos + 1, d);
    
    if (!fname) {
        write(2, "syntax error near redirection\n", 30);
        return (1);
    }
    
    cmd_part = extract_command_before_redir(line, pos);
    tab = decompose(cmd_part, " \t\n");
    free(cmd_part);
    
    d->fd = open(fname, O_RDONLY);
    free(fname);
    
    if (d->fd == -1) {
        perror("open");
        free_array(tab);
        return (1);
    }
    
    d->fd_dup = dup(STDIN_FILENO);
    dup2(d->fd, STDIN_FILENO);
    
    if (is_builtin(tab[0])) {
        execute_builtins(tab, &mod_env, d);
    } else {
        get_binary_path(tab, env, d);
        execute(tab, env, d);
    }
    
    dup2(d->fd_dup, STDIN_FILENO);
    close(d->fd);
    close(d->fd_dup);
    
    free_array(tab);
    return (1);
}

// Gère la redirection d'erreur (2> et 2>>)
int handle_stderr_output(char *line, char **env, data *d, int pos, list_t *mod_env)
{
    char *cmd_part;
    char *fname;
    char **tab;
    int append = 0;
    
    if (line[pos + 2] == '>') {
        append = 1;
        fname = extract_filename_after_redir(line, pos + 3, d);
    } else {
        fname = extract_filename_after_redir(line, pos + 2, d);
    }
    
    if (!fname) {
        write(2, "syntax error near redirection\n", 30);
        return (1);
    }
    
    cmd_part = extract_command_before_redir(line, pos);
    tab = decompose(cmd_part, " \t\n");
    free(cmd_part);
    
    if (append)
        d->fd = open(fname, O_WRONLY | O_APPEND | O_CREAT, 0664);
    else
        d->fd = open(fname, O_TRUNC | O_WRONLY | O_CREAT, 0664);
    
    free(fname);
    
    if (d->fd == -1) {
        perror("open");
        free_array(tab);
        return (1);
    }
    
    d->fd_dup = dup(STDERR_FILENO);
    dup2(d->fd, STDERR_FILENO);
    
    if (is_builtin(tab[0])) {
        execute_builtins(tab, &mod_env, d);
    } else {
        get_binary_path(tab, env, d);
        execute(tab, env, d);
    }
    
    dup2(d->fd_dup, STDERR_FILENO);
    close(d->fd);
    close(d->fd_dup);
    
    free_array(tab);
    return (1);
}

// Gère la redirection combinée stdout+stderr (>& et >>&)
int handle_combined_output(char *line, char **env, data *d, int pos, list_t *mod_env)
{
    char *cmd_part;
    char *fname;
    char **tab;
    int append = 0;
    
    if (line[pos] == '>' && line[pos + 1] == '>' && line[pos + 2] == '&') {
        append = 1;
        fname = extract_filename_after_redir(line, pos + 3, d);
    } else {
        fname = extract_filename_after_redir(line, pos + 2, d);
    }
    
    if (!fname) {
        write(2, "syntax error near redirection\n", 30);
        return (1);
    }
    
    cmd_part = extract_command_before_redir(line, pos);
    tab = decompose(cmd_part, " \t\n");
    free(cmd_part);
    
    if (append)
        d->fd = open(fname, O_WRONLY | O_APPEND | O_CREAT, 0664);
    else
        d->fd = open(fname, O_TRUNC | O_WRONLY | O_CREAT, 0664);
    
    free(fname);
    
    if (d->fd == -1) {
        perror("open");
        free_array(tab);
        return (1);
    }
    
    d->fd_dup = dup(STDOUT_FILENO);
    d->fd_dup2 = dup(STDERR_FILENO);
    dup2(d->fd, STDOUT_FILENO);
    dup2(d->fd, STDERR_FILENO);
    
    if (is_builtin(tab[0])) {
        execute_builtins(tab, &mod_env, d);
    } else {
        get_binary_path(tab, env, d);
        execute(tab, env, d);
    }
    
    dup2(d->fd_dup, STDOUT_FILENO);
    dup2(d->fd_dup2, STDERR_FILENO);
    close(d->fd);
    close(d->fd_dup);
    close(d->fd_dup2);
    
    free_array(tab);
    return (1);
}

// Détecte et gère les redirections
int simple_redirection(char *line, char **env, data *d, list_t *mod_env)
{
    int i = 0;
    
    while (line[i]) {
        if (line[i] == '>' && line[i + 1] == '>' && line[i + 2] == '&') {
            return handle_combined_output(line, env, d, i, mod_env);
        }
        if (line[i] == '>' && line[i + 1] == '&') {
            return handle_combined_output(line, env, d, i, mod_env);
        }
        if (line[i] == '2' && line[i + 1] == '>' && line[i + 2] == '>') {
            return handle_stderr_output(line, env, d, i, mod_env);
        }
        if (line[i] == '2' && line[i + 1] == '>') {
            return handle_stderr_output(line, env, d, i, mod_env);
        }
        if (line[i] == '>' && line[i + 1] == '>') {
            return handle_simple_output(line, env, d, i, mod_env);
        }
        if (line[i] == '>') {
            return handle_simple_output(line, env, d, i, mod_env);
        }
        if (line[i] == '<') {
            return handle_simple_input(line, env, d, i, mod_env);
        }
        
        i++;
    }
    
    return (0);
}