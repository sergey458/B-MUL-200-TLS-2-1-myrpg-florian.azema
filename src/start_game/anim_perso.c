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

static void init_world(game_t *game)
{
    sfSprite_setPosition(game->perso, midle_screen);
    sfSprite_setScale(game->perso, scale_game);
    sfSprite_setColor(game->perso, no_opacity);
    game->persorect.left = 0;
    game->persorect.top = game->sexe_perso;
    game->persorect.width = 65;
    game->persorect.height = 60;
    game->stats = -1;
    sfSprite_setTextureRect(game->perso, game->persorect);
}

void moove_perso(game_t *game)
{
    if (sfKeyboard_isKeyPressed(sfKeyLeft) == sfTrue) {
        game->persorect.top = 60 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
    }
    if (sfKeyboard_isKeyPressed(sfKeyUp) == sfTrue) {
        game->persorect.top = 180 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
    }
    if (sfKeyboard_isKeyPressed(sfKeyRight) == sfTrue) {
        game->persorect.top = 120 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
    }
    if (sfKeyboard_isKeyPressed(sfKeyDown) == sfTrue) {
        game->persorect.top = 0 + game->sexe_perso;
        sfSprite_setTextureRect(game->perso, game->persorect);
    }
        
}

void draw_perso(game_t *game, start_t *start)
{
    if (start->scene == WORLD) {
        if (game->stats != -1)
            init_world(game);
        moove_perso(game);
        sfRenderWindow_drawSprite(start->my_rpg, game->perso, NULL);
    }
}