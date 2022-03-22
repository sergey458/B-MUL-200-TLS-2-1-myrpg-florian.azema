/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** main body rpg, game loop ...
*/

#include "rpg.h"

void create_sprite(char *path, sfSprite **sprite, sfTexture **texture,
sfVector2f *basepos)
{
    sfVector2f no_pos = {0, 0};

    *sprite = sfSprite_create();
    *texture = sfTexture_createFromFile(path, NULL);
    sfSprite_setTexture(*sprite, *texture, sfTrue);
    if (basepos == NULL) {
        sfSprite_setPosition(*sprite, no_pos);
    } else
        sfSprite_setPosition(*sprite, *basepos);
}

void my_rpg(void)
{
    start_t *start = malloc(sizeof(start_t));

    init_start(start);
    while (sfRenderWindow_isOpen(start->my_rpg)) {
        sfRenderWindow_clear(start->my_rpg, sfBlack);
        handle_start_menu(start);
        manage_event(start);
        sfRenderWindow_display(start->my_rpg);
    }
}

int helper(int ac, char **argv)
{
    if (ac > 1)
        if (my_strcmp(argv[1], "-h") == 0) {
            return EXIT_HELPER;
        }
    return 1;
}

int main(int argc, char **argv)
{
    if (helper(argc, argv) == EXIT_HELPER)
        return EXIT_HELPER;
    my_rpg();
    return 0;
}
