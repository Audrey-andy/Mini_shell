/*
** Universite d'Artois, 2025
** mysh
** File description:
** variable expansion
*/

#include "../include/mysh.h"

char *extract_var_name(char *str, int *pos)
{
    int start = *pos + 1;  
    int end = start;
    char *name;
    
    while (str[end] && (str[end] == '_' || 
           (str[end] >= 'a' && str[end] <= 'z') ||
           (str[end] >= 'A' && str[end] <= 'Z') ||
           (str[end] >= '0' && str[end] <= '9'))) {
        end++;
    }
    
    if (end == start)
        return (NULL);
    
    name = malloc(sizeof(char) * (end - start + 1));
    for (int i = 0; i < end - start; i++)
        name[i] = str[start + i];
    name[end - start] = '\0';
    
    *pos = end - 1;
    return (name);
}

char *expand_variables(char *str, data *d)
{
    char *result = malloc(sizeof(char) * 4096);
    int i = 0, j = 0;
    
    result[0] = '\0';
    
    while (str[i]) {
        if (str[i] == '$' && str[i + 1] && str[i + 1] != ' ') {
            char *var_name = extract_var_name(str, &i);
            char *value = NULL;
            
            if (var_name) {
                // Cherche d'abord dans variables locales (priorité)
                value = get_local_var(d, var_name);
                
                if (value == NULL)
                    value = get_shared_var(d, var_name);
                
                if (value) {
                    for (int k = 0; value[k]; k++)
                        result[j++] = value[k];
                    
                    if (get_local_var(d, var_name) == NULL)
                        free(value);
                }
                
                free(var_name);
            } else {
                result[j++] = str[i];
            }
        } else {
            result[j++] = str[i];
        }
        i++;
    }
    
    result[j] = '\0';
    return (result);
}