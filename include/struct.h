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
    #define __MY_STRUCT__$
    enum game_scene_s {
        START_MENU,
        START_GAME,
        NEW_GAME_NAME,
        NEW_GAME_START,
        WORLD,
        MENU,
        FIGHT,
    };
    enum start_status_s {
        PROF,
        GENDER,
        NAME,
        START_AVENTURE,
    };
    enum map_pos_s {
        HOUSE_START,
        CITY,
    };
    typedef struct saves_s {
        char *save_file;
        sfText *saveText;
        sfFont *fontsave;
        char current_save[256];
        int carac;
        int file_length;
        int load_save;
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
        sfSprite *button_start;
        sfIntRect button_rect;
        sfTexture *texture_button_start;
        sfSound *sound;
        sfSoundBuffer *soundbuffer;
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
    } start_t;
    typedef struct game_s {
        sfSprite *perso;
        sfTexture *texture_perso;
        sfSprite *menu;
        sfIntRect menurect;
        sfTexture *texture_menu;
        sfSprite *chen;
        sfTexture *texture_chen;
        sfIntRect persorect;
        sfIntRect insiderect;
        sfIntRect extrect;
        sfTexture *texture_text_box;
        sfSprite *text_box;
        sfTexture *texture_inside;
        sfSprite *inside;
        sfTexture *texture_ext;
        sfSprite *ext;
        sfText *prestext;
        sfText *name_text;
        sfFont *pokefont;
        int load;
        int sexe_perso;
        int text_char;
        int persoleft;
        float text_s;
        int count;
        int pos_x;
        int pos_y;
        int stats;
        char name[15];
        sfClock *text_c;
        sfTime text_t;
        sfClock *perso_c;
        sfTime perso_t;
        float perso_s;
        int is_anim;
        char display[2048];
        char stock[2048];
        sfVector2f pos;
        enum start_status_s status;
        enum map_pos_s map;
        int i;
    } game_t;
#endif
