/*
** EPITECH PROJECT, 2022
** rpg
** File description:
** main body rpg, game loop ...
*/

#include "rpg.h"

char *strncpd(char *str, char *str2, int n)
{
    for (int i = n, j = 0; str2[j] != '\0'; i++, j++) {
        str[i] = str2[j];
    }
    return str;
}

char *inser_str(char *str, char *str2, int n)
{
    int j = n;
    int i = n;
    char *temp = malloc(sizeof(char) * strlen(str));

    for (; str[j] != '\n'; j++);
    for (int k = 0; str[j] != '\0';j++, k++)
        temp[k] = str[j];
    for (int k = 0; str2[k] != '\0'; k++, i++)
        str[i] = str2[k];
    for (int k = 0; temp[k] != '\0'; k++, i++)
        str[i] = temp[k];
    return str;
}

void save_game(game_t *game, start_t *start)
{
    const char* filename = "assets/save.txt";
    int fd = open(filename, O_WRONLY);
    int i = strlen(start->saves->save_file);

    start->saves->carac = 0;
    start->saves->carac = my_strcmpn(start->saves->current_save, start->saves->save_file, start->saves->carac);
    if (start->saves->carac == -1) {
        start->saves->save_file = strncpd(start->saves->save_file, "SAVE NAME:", i);
        i += 10;
        start->saves->save_file = strncpd(start->saves->save_file, start->saves->current_save, i);
        i += strlen(start->saves->current_save);
        start->saves->save_file = strncpd(start->saves->save_file, "\nSEXE:\nPOSX:\nPOSY:\nSCENE1:\nSCENE2:\n", i);
        i += 25;
    }
    start->scene = WORLD;
    start->saves->carac = my_strcmpn(start->saves->current_save, start->saves->save_file, start->saves->carac);
    start->saves->carac = my_strcmpn("SEXE:", start->saves->save_file, start->saves->carac);
    start->saves->save_file = inser_str(start->saves->save_file, my_itoa(game->sexe_perso), start->saves->carac);
    start->saves->carac = my_strcmpn("POSX:", start->saves->save_file, start->saves->carac);
    start->saves->save_file = inser_str(start->saves->save_file, my_itoa(game->pos_x), start->saves->carac);
    start->saves->carac = my_strcmpn("POSY:", start->saves->save_file, start->saves->carac);
    start->saves->save_file = inser_str(start->saves->save_file, my_itoa(game->pos_y), start->saves->carac);
    start->saves->carac = my_strcmpn("SCENE1:", start->saves->save_file, start->saves->carac);
    start->saves->save_file = inser_str(start->saves->save_file, my_itoa(game->map), start->saves->carac);
    start->saves->carac = my_strcmpn("SCENE2:", start->saves->save_file, start->saves->carac);
    start->saves->save_file = inser_str(start->saves->save_file, my_itoa(game->status), start->saves->carac);
    start->saves->carac += my_strlen(my_itoa(game->stats));
    start->saves->save_file[start->saves->carac + 1] = '\0';
    write(fd, start->saves->save_file, strlen(start->saves->save_file));
    close(fd);
}

void menu_detect(game_t *game, start_t *start)
{
    sfVector2f set_pos_menu = { 1100, 300 };
    static sfVector2f button_pos = {1283, 457};
    sfVector2f pos_save = {1320, 560};
    char save_txt[] = "save";

    if (start->scene == MENU) {
        if (sfKeyboard_isKeyPressed(sfKeyLeft) == sfTrue)
            button_pos.x = 1283;
        if (sfKeyboard_isKeyPressed(sfKeyUp) == sfTrue)
            button_pos.y = 457;
        if (sfKeyboard_isKeyPressed(sfKeyRight) == sfTrue)
            button_pos.x = 1480;
        if (sfKeyboard_isKeyPressed(sfKeyDown) == sfTrue)
            button_pos.y = 555;
        if (sfKeyboard_isKeyPressed(sfKeyA) == sfTrue && button_pos.x == 1283 && button_pos.y == 555)
            save_game(game, start);
        game->menurect.top = 50;
        game->menurect.width = 750;
        game->menurect.height = 500;
        sfSprite_setTextureRect(game->menu, game->menurect);
        sfSprite_setPosition(game->menu, set_pos_menu);
        sfRenderWindow_drawSprite(start->my_rpg, game->menu, NULL);
        game->menurect.top = 0;
        game->menurect.width = 200;
        game->menurect.height = 50;
        sfSprite_setTextureRect(game->menu, game->menurect);
        sfSprite_setPosition(game->menu, button_pos);
        sfRenderWindow_drawSprite(start->my_rpg, game->menu, NULL);
        sfText_setString(game->name_text, save_txt);
        sfText_setPosition(game->name_text, pos_save);
        sfRenderWindow_drawText(start->my_rpg, game->name_text, NULL);
    }
}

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

char *put_save(start_t *start)
{
    char *temp = NULL;
    int i;

    temp = malloc(256);
    for (i = 0; start->saves->save_file[start->saves->carac] != '\n' &&
    start->saves->save_file[start->saves->carac] != '\0'; i++, start->saves->carac++) {
        temp[i] = start->saves->save_file[start->saves->carac];
    }
    temp[i] = '\0';
    return temp;
}

void load_save(game_t *game, start_t *start)
{
    if (start->saves->load_save == 1) {
        game->perso_c = sfClock_create();
        game->text_c = sfClock_create();
        game->name_text = sfText_create();
        game->pokefont = sfFont_createFromFile("assets/pokemon.ttf");
        sfText_setColor(game->name_text, sfBlack);
        sfText_setFont(game->name_text, game->pokefont);
        create_sprite("assets/text_box.png", &game->text_box, &game->texture_text_box,
        NULL);
        create_sprite("assets/perso.png", &game->perso, &game->texture_perso, NULL);
        start->saves->carac = 0;
        start->saves->carac = my_strcmpn(start->saves->current_save, start->saves->save_file, start->saves->carac);
        start->saves->carac = my_strcmpn("SEXE:", start->saves->save_file, start->saves->carac);
        game->sexe_perso = my_atoi(put_save(start));
        start->saves->carac = my_strcmpn("POSX:", start->saves->save_file, start->saves->carac);
        game->pos_x = my_atoi(put_save(start));
        start->saves->carac = my_strcmpn("POSY:", start->saves->save_file, start->saves->carac);
        game->pos_y = my_atoi(put_save(start));
        start->saves->carac = my_strcmpn("SCENE1:", start->saves->save_file, start->saves->carac);
        game->map = my_atoi(put_save(start));
        start->saves->carac = my_strcmpn("SCENE2:", start->saves->save_file, start->saves->carac);
        game->status = my_atoi(put_save(start));
        start->scene = WORLD;
        start->saves->load_save = 2;
    }
}

void my_rpg(void)
{
    start_t *start = malloc(sizeof(start_t));
    game_t *game = malloc(sizeof(game_t));

    init_start(start, game);
    while (sfRenderWindow_isOpen(start->my_rpg)) {
        sfRenderWindow_clear(start->my_rpg, sfBlack);
        load_save(game, start);
        manage_event(start, game);
        handle_start_menu(start);
        game_launch(game, start);
        draw_map(game, start);
        draw_perso(game, start);
        menu_detect(game, start);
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
