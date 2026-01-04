/*
** Universite d'Artois, 2025
** mysh
** File description:
** status builtin
*/

#include "../include/mysh.h"

// Affiche le statut de la dernière commande exécutée
void status_builtin(data *d)
{
    if (d->last_cmd == NULL) {
        write(1, "No command executed yet.\n", 25);
        return;
    }

    if (d->last_status == -1) {
        my_putstr(d->last_cmd, 1);
        write(1, " terminé anormalement\n", 23);
    } else {
        my_putstr(d->last_cmd, 1);
        write(1, " terminé avec comme code de retour ", 37);
        // Conversion du status en string
        char status_str[12];
        int i = 0, num = d->last_status;
        
        if (num == 0) {
            status_str[i++] = '0';
        } else {
            char temp[12];
            int j = 0;
            while (num > 0) {
                temp[j++] = (num % 10) + '0';
                num /= 10;
            }
            while (j > 0) {
                status_str[i++] = temp[--j];
            }
        }
        status_str[i] = '\0';
        my_putstr(status_str, 1);
        write(1, "\n", 1);
    }
}