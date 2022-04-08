/*
** EPITECH PROJECT, 2022
** draw_game
** File description:
** draw_game
*/

#include "rpg.h"

void draw_map(game_t *game, start_t *start)
{
    static int load = 0;
    static char buff[10000];
    if (start->scene == WORLD) {
        if (game->stats != -1)
            init_world(game);
    sfVector2f pos = {0, 0};
    int i = 0;
    if (load == 0) {
        create_sprite("assets/tileset_int.png", &game->inside, &game->texture_inside, NULL);
        int fd = open("assets/map.txt", O_RDONLY);
        read(fd, buff, (10000));
        close(fd);
        load = 1;
    }
    for (i = 0; i != 4234;) {
        if (buff[i] == '\n') {
            pos.x = 0;
            pos.y += 32;
            i += 1;
        }
        if (buff[i] == 'a' && buff[i + 1] == '0') {
            i += 2;
            pos.x += 32;
        }
        if (buff[i] == 'a' && buff[i + 1] == '1') {
            game->insiderect.left = 0;
            game->insiderect.top = 0;
            game->insiderect.height = 33;
            game->insiderect.width = 33;
            sfSprite_setTextureRect(game->inside, game->insiderect);
            sfSprite_setPosition(game->inside, pos);
            sfRenderWindow_drawSprite(start->my_rpg, game->inside, NULL);
            i += 2;
            pos.x += 32;
        }
    }
    }
}
