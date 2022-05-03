/*
** EPITECH PROJECT, 2022
** B-MUL-200-TLS-2-1-myrpg-florian.azema
** File description:
** sound
*/

#include "rpg.h"

void gen_sound(buttons_t *button)
{
    button->soundbuffer = sfSoundBuffer_createFromFile("assets/click.ogg");
    button->sound = sfSound_create();
    sfSound_setBuffer(button->sound, button->soundbuffer);
}
