/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** main start menu
*/

#include "rpg.h"

void a_to_j(sfKeyCode code, char *str)
{
    if (code == (sfKeyA))
        str[my_strlen(str)] = 'a';
    if (code == (sfKeyB))
        str[my_strlen(str)] = 'b';
    if (code == (sfKeyC))
        str[my_strlen(str)] = 'c';
    if (code == (sfKeyD))
        str[my_strlen(str)] = 'd';
    if (code == (sfKeyE))
        str[my_strlen(str)] = 'e';
    if (code == (sfKeyF))
        str[my_strlen(str)] = 'f';
    if (code == (sfKeyG))
        str[my_strlen(str)] = 'g';
    if (code == (sfKeyH))
        str[my_strlen(str)] = 'h';
    if (code == (sfKeyI))
        str[my_strlen(str)] = 'i';
    if (code == (sfKeyJ))
        str[my_strlen(str)] = 'j';
}

void k_to_t(sfKeyCode code, char *str)
{
    if (code == (sfKeyK))
        str[my_strlen(str)] = 'k';
    if (code == (sfKeyL))
        str[my_strlen(str)] = 'l';
    if (code == (sfKeyM))
        str[my_strlen(str)] = 'm';
    if (code == (sfKeyN))
        str[my_strlen(str)] = 'n';
    if (code == (sfKeyO))
        str[my_strlen(str)] = 'o';
    if (code == (sfKeyP))
        str[my_strlen(str)] = 'p';
    if (code == (sfKeyQ))
        str[my_strlen(str)] = 'q';
    if (code == (sfKeyR))
        str[my_strlen(str)] = 'r';
    if (code == (sfKeyS))
        str[my_strlen(str)] = 's';
    if (code == (sfKeyT))
        str[my_strlen(str)] = 't';
}

void u_to_z(sfKeyCode code, char *str)
{
    if (code == sfKeyU)
        str[my_strlen(str)] = 'u';
    if (code == (sfKeyV))
        str[my_strlen(str)] = 'v';
    if (code == (sfKeyW))
        str[my_strlen(str)] = 'w';
    if (code == (sfKeyX))
        str[my_strlen(str)] = 'x';
    if (code == (sfKeyY))
        str[my_strlen(str)] = 'y';
    if (code == (sfKeyZ))
        str[my_strlen(str)] = 'z';
    if (code == (sfKeySpace))
        str[my_strlen(str)] = ' ';
}


void manage_key (sfKeyCode code, char *str)
{
    if (strlen(str) <= 10) {
        a_to_j(code, str);
        k_to_t(code, str);
        u_to_z(code, str);
    }
    if ( code == (sfKeyBack))
        str[my_strlen(str) - 1] = '\0';
}
