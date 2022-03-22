/*
** EPITECH PROJECT, 2021
** mystruct
** File description:
** struct init
*/

#include <SFML/Audio.h>
#include <SFML/Window.h>
#include <SFML/System.h>
#include <SFML/Graphics.h>

#ifndef __MY_STRUCT__
    #define __MY_STRUCT__
    enum buttons_on {
        PREV,
        NEXT,
        START,
    };
    enum game_scene_s {
        START_MENU,
    };
    typedef struct saves_s {
        char *save_file;
        sfText *saveText;
        sfFont *fontsave;
        char current_save[256];
        int carac;
    } saves_t;
    typedef struct birds_s {
        float bird_s;
        sfClock *bird_c;
        sfTime bird_t;
        sfIntRect bird_rect;
        sfSprite *birds_start;
        sfTexture *texture_birds_start;
        sfVector2f bird_pos[6];
    } birds_t;
    typedef struct clouds_s {
        sfTexture *texture_cloud_start;
        sfSprite *cloud_start;
        sfSprite *cloud_start_2;
        sfClock *cloud_c;
        sfTime cloud_t;
        float cloud_s;
    } clouds_t;
    typedef struct buttons_s {
        enum buttons_on mouse_on;
        sfSprite *button_start;
        sfIntRect button_rect;
        sfTexture *texture_button_start;
    } buttons_t;
    typedef struct start_s {
        enum game_scene_s scene;
        sfRenderWindow *my_rpg;
        sfTexture *texture_menu_background;
        sfSprite *menu_background;
        birds_t *birds;
        clouds_t *clouds;
        buttons_t *buttons;
        saves_t *saves;
    } start_t ;
#endif
