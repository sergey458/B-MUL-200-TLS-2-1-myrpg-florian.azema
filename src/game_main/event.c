/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** event game
*/

#include "rpg.h"

void manage_event(start_t *start, game_t *game)
{
    sfEvent event;
    memset(&event, 0, sizeof(sfEvent));

    while (sfRenderWindow_pollEvent(start->my_rpg, &event)) {
        if ((event.type == sfEvtMouseButtonPressed || event.type == sfEvtKeyPressed)
        && start->scene == START_MENU)
            is_button_pressed(start);
        if ((event.type == sfEvtKeyPressed || event.type == sfEvtMouseButtonPressed)
        && start->scene == NEW_GAME_NAME && my_strcmp("Enter Name", start->saves->current_save) != 0) {
            is_new_game(start);
        }
        if ((event.type == sfEvtKeyPressed && sfKeyboard_isKeyPressed(sfKeyEnter) == sfTrue) && start->scene == WORLD)
            start->scene = MENU;
        if (event.type == sfEvtKeyPressed && game->status == NAME) {
            manage_key(event.key.code, game->name);
        }
        if (event.type == sfEvtKeyPressed && start->scene == WORLD) {
            if (sfKeyboard_isKeyPressed(sfKeyLeft) == sfTrue || sfKeyboard_isKeyPressed(sfKeyRight) == sfTrue
            || sfKeyboard_isKeyPressed(sfKeyDown) == sfTrue || sfKeyboard_isKeyPressed(sfKeyUp) == sfTrue)
                is_fight(start, game);
        }
        if (event.type == sfEvtKeyPressed && start->scene == NEW_GAME_NAME) {
            manage_key(event.key.code, start->saves->current_save);
            sfText_setString(start->saves->saveText, start->saves->current_save);
        }
    }
}

