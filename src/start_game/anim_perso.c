/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** main body rpg, game loop ...
*/

#include "rpg.h"

static const sfVector2f midle_screen = {920, 480};
static const sfVector2f scale_game = {1.4, 1.4};
static const sfColor no_opacity = {255, 255, 255, 255};

void init_world(game_t *game)
{
    sfSprite_setPosition(game->perso, midle_screen);
    sfSprite_setScale(game->perso, scale_game);
    sfSprite_setColor(game->perso, no_opacity);
    game->persorect.left = 0;
    game->persorect.top = game->sexe_perso;
    game->persorect.width = 65;
    game->persorect.height = 60;
    game->stats = -1;
    game->is_anim = 0;
    game->pos_x = 0;
    game->pos_y = 0;
    sfSprite_setTextureRect(game->perso, game->persorect);
}

void anim_perso(game_t *game)
{
    if (game->perso_s >= 0.12 && game->is_anim != 0) {
        game->persorect.left += 65;
        if (game->persorect.left >= 240) {
            game->persorect.left = 0;
            game->is_anim = 0;
        }
        sfSprite_setTextureRect(game->perso, game->persorect);
        sfClock_restart(game->perso_c);
    }
}

void moove_perso(game_t *game)
{
    game->perso_t = sfClock_getElapsedTime(game->perso_c);
    game->perso_s = game->perso_t.microseconds / 1000000.0;
    if (sfKeyboard_isKeyPressed(sfKeyLeft) == sfTrue && game->is_anim == 0) {
        game->persorect.top = 60 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
        game->is_anim = 1;
    }
    if (sfKeyboard_isKeyPressed(sfKeyUp) == sfTrue && game->is_anim == 0) {
        game->persorect.top = 180 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
        game->is_anim = 2;
    }
    if (sfKeyboard_isKeyPressed(sfKeyRight) == sfTrue && game->is_anim == 0) {
        game->persorect.top = 120 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
        game->is_anim = 3;
    }
    if (sfKeyboard_isKeyPressed(sfKeyDown) == sfTrue && game->is_anim == 0) {
        game->persorect.top = 0 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
        game->is_anim = 4;
    }
    anim_perso(game);
}

void draw_perso(game_t *game, start_t *start)
{
    if (start->scene == WORLD) {
        moove_perso(game);
        sfRenderWindow_drawSprite(start->my_rpg, game->perso, NULL);
    }
}
