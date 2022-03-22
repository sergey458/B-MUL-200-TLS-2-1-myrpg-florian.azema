/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** event game
*/

#include "rpg.h"

void manage_event(start_t *start)
{
    sfEvent event;
    memset(&event, 0, sizeof(sfEvent));

    while (sfRenderWindow_pollEvent(start->my_rpg, &event)) {
        if (event.type == sfEvtMouseButtonPressed && start->scene == START_MENU)
            is_button_pressed(start);
    }

}
