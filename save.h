/*
 * File: save.h
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Header file for save/load game functionality.
 */

#ifndef SAVE_H
#define SAVE_H

#include "spaceinvaders.h"

#define SAVEGAME_FILE "savegame.dat"

int savegame(const Gamestate *state);
int loadgame(Gamestate *state);

#endif
