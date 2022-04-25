/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** main body rpg, game loop ...
*/

#include "rpg.h"
#include <time.h>

static const sfVector2f midle_screen = {950, 480};
static const sfVector2f scale_game = {1, 1};
static const sfColor no_opacity = {255, 255, 255, 255};
static const char hitbox_house[40][60] = {
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOXOOXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOXOOXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOXOOXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOXOOXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOXXXXXXXXXXXXXXXXXXXXXXXXOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOXXXOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOXXXOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOAAAOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
};

static const char hitbox_city[60][120] = {
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXBBXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXBBXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXOOOOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXOOOOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXOOOOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXAXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXXO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
    {"OOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOOO"},
};

void init_world(game_t *game, start_t *start)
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
    if (game->map == HOUSE_START)
        game->i = 1;
    if (game->map == CITY)
        game->i = 2;
    if (start->saves->load_save != 2) {
        game->pos_x = 0;
        game->pos_y = 0;
    }
    create_sprite("assets/menu.png", &game->menu, &game->texture_menu, NULL);
    sfSprite_setTextureRect(game->perso, game->persorect);
}

void is_fight(start_t *start, game_t *game)
{
    int alea = -1;

    if (game->map == CITY ) {
        if (hitbox_city[17 - (game->pos_y / 32)][30 - (game->pos_x / 32)] == 'B') {
            srand(time(NULL));
            alea = (rand() % (100));
        }
        if (alea >= 0 && alea <= 10)
            start->scene = FIGHT;
    }
}

void anim_perso(game_t *game)
{
    static int i = 0;
    static int j = 0;
    static int k = 0;

    if (game->perso_s >= 0.07 && game->is_anim != 0 && game->map == HOUSE_START) {
        game->persorect.left += 65;
        if (i == 0) {
            
            if (game->is_anim == 1 && hitbox_house[16 - (game->pos_y / 32)][29 - (game->pos_x / 32)] != 'O')
                k = 1;
            if (game->is_anim == 4 && hitbox_house[17 - (game->pos_y / 32)][30 - (game->pos_x / 32)] != 'O')
                k = 1;
            if (game->is_anim == 2 && hitbox_house[15 - (game->pos_y / 32)][30 - (game->pos_x / 32)] != 'O')
                k = 1;
            if (game->is_anim == 3 && hitbox_house[16 - (game->pos_y / 32)][31 - (game->pos_x / 32)] != 'O')
                k = 1;
            if (game->is_anim == 4 && hitbox_house[17 - (game->pos_y / 32)][30 - (game->pos_x / 32)] == 'A') {
                game->map = CITY;
                game->pos_y = -192;
                game->pos_x = 256;
                game->i = 2;
            }
        }
        i += 1;
        if (game->is_anim == 1 && k == 1) {
            game->pos_x += 8;
        }
        if (game->is_anim == 2 && k == 1)
            game->pos_y += 8;
        if (game->is_anim == 4 && k == 1)
            game->pos_y -= 8;
        if (game->is_anim == 3 && k == 1)
            game->pos_x -= 8;
        if (i >= 4) {
            i = 0;
            k = 0;
            game->persorect.left = 0;
            game->is_anim = 0;
        }
        sfSprite_setTextureRect(game->perso, game->persorect);
        sfClock_restart(game->perso_c);
    }
    if (game->perso_s >= 0.07 && game->is_anim != 0 && game->map == CITY) {
        game->persorect.left += 65;
        if (i == 0) {
            if (game->is_anim == 1 && hitbox_city[16 - (game->pos_y / 32)][29 - (game->pos_x / 32)] != 'O')
                j = 1;
            if (game->is_anim == 4 && hitbox_city[17 - (game->pos_y / 32)][30 - (game->pos_x / 32)] != 'O')
                j = 1;
            if (game->is_anim == 2 && hitbox_city[15 - (game->pos_y / 32)][30 - (game->pos_x / 32)] != 'O')
                j = 1;
            if (game->is_anim == 3 && hitbox_city[16 - (game->pos_y / 32)][31 - (game->pos_x / 32)] != 'O')
                j = 1;
            if (game->is_anim == 2 && hitbox_city[16 - (game->pos_y / 32)][30 - (game->pos_x / 32)] == 'A') {
                game->map = HOUSE_START;
                game->pos_x = 192;
                game->pos_y = -352;
                game->i = 1;
            }
        }
        if (game->is_anim == 1 && j == 1) {
            game->pos_x += 8;
        }
        if (game->is_anim == 2 && j == 1)
            game->pos_y += 8;
        if (game->is_anim == 4 && j == 1)
            game->pos_y -= 8;
        if (game->is_anim == 3 && j == 1)
            game->pos_x -= 8;
        i += 1;
        if (i >= 4) {
            i = 0;
            j = 0;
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
    }
    if (start->scene == WORLD || start->scene == MENU) {
        sfRenderWindow_drawSprite(start->my_rpg, game->perso, NULL);
    }
}
