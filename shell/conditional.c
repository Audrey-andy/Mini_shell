/*
** Universite d'Artois, 2025
** mysh
** File description:
** conditional execution && and ||
*/

#include "../include/mysh.h"

typedef struct cmd_part {
    char *command;
    char *operator;  
} cmd_part_t;

// Compte le nombre d'opérateurs conditionnels
int count_conditional_ops(char *line)
{
    int count = 1;  
    int i = 0;

    while (line[i]) {
        if (line[i] == '&' && line[i + 1] == '&') {
            count++;
            i += 2;
        } else if (line[i] == '|' && line[i + 1] == '|') {
            count++;
            i += 2;
        } else {
            i++;
        }
    }

    return count;
}

// Parse une ligne avec des opérateurs conditionnels
cmd_part_t *parse_conditional_line(char *line, int *nb_parts)
{
    cmd_part_t *parts;
    int count = count_conditional_ops(line);
    int part_idx = 0;
    int i = 0, start = 0;

    parts = malloc(sizeof(cmd_part_t) * count);
    *nb_parts = count;

    while (line[i]) {
        if (line[i] == '&' && line[i + 1] == '&') {
            parts[part_idx].command = malloc(i - start + 1);
            for (int j = 0; j < i - start; j++)
                parts[part_idx].command[j] = line[start + j];
            parts[part_idx].command[i - start] = '\0';

            parts[part_idx].operator = my_strdup("&&");

            part_idx++;
            i += 2;

            while (line[i] == ' ' || line[i] == '\t')
                i++;

            start = i;
        } else if (line[i] == '|' && line[i + 1] == '|') {
            parts[part_idx].command = malloc(i - start + 1);
            for (int j = 0; j < i - start; j++)
                parts[part_idx].command[j] = line[start + j];
            parts[part_idx].command[i - start] = '\0';

            parts[part_idx].operator = my_strdup("||");

            part_idx++;
            i += 2;

            while (line[i] == ' ' || line[i] == '\t')
                i++;

            start = i;

        } else {
            i++;
        }
    }

    parts[part_idx].command = my_strdup(&line[start]);
    parts[part_idx].operator = NULL;

    return parts;
}

// Libère les parties de commandes
void free_cmd_parts(cmd_part_t *parts, int nb_parts)
{
    for (int i = 0; i < nb_parts; i++) {
        free(parts[i].command);
        if (parts[i].operator)
            free(parts[i].operator);
    }
    free(parts);
}

// Vérifie la présence d'opérateurs conditionnels
int has_conditional_operator(char *line)
{
    int i = 0;

    while (line[i]) {
        if ((line[i] == '&' && line[i + 1] == '&') ||
            (line[i] == '|' && line[i + 1] == '|'))
            return (1);
        i++;
    }

    return (0);

}

// Gère l'exécution conditionnelle avec && et ||
int handle_conditional(char *line, char **env, list_t *mod_env, data *d)
{
    cmd_part_t *parts;
    int nb_parts;
    int last_status;
    
    if (!has_conditional_operator(line))
        return (0);
    
    parts = parse_conditional_line(line, &nb_parts);
    
    pipeline(parts[0].command, env, mod_env, d);
    last_status = d->last_status;
    
    for (int i = 0; i < nb_parts - 1; i++) {
        if (parts[i].operator == NULL)
            break;
        
        if (my_strcmp(parts[i].operator, "&&") == 0) {
            if (last_status == 0) {
                pipeline(parts[i + 1].command, env, mod_env, d);
                last_status = d->last_status;
            }
        } else if (my_strcmp(parts[i].operator, "||") == 0) {
            if (last_status != 0) {
                pipeline(parts[i + 1].command, env, mod_env, d);
                last_status = d->last_status;
            }
        }
    }
    
    free_cmd_parts(parts, nb_parts);
    return (1);
}