/*
 * File: save.c
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Implementation of game state persistence (save/load).
 */

#include "save.h"

int savegame(const Gamestate *state) {
    FILE *file = fopen(SAVEGAME_FILE, "wb");
    if (!file) return 0;

    // save basic data (NO POINTERS)
    fwrite(&state->width, sizeof(int), 1, file);
    fwrite(&state->height, sizeof(int), 1, file);
    fwrite(&state->score, sizeof(int), 1, file);
    fwrite(&state->victory, sizeof(int), 1, file);
    fwrite(&state->laseready, sizeof(int), 1, file);
    fwrite(&state->playerpos, sizeof(int), 1, file);
    fwrite(&state->i, sizeof(int), 1, file);
    fwrite(&state->direction, sizeof(char), 1, file);
    fwrite(&state->currentEnemies, sizeof(int), 1, file);
    fwrite(&state->drop, sizeof(int), 1, file);
    fwrite(&state->totalEnemies, sizeof(int), 1, file);

    // save world grid
    for (int y = 0; y < state->height; y++) {
        fwrite(state->world[y], sizeof(char), state->width, file);
    }

    fclose(file);
    return 1;
}


int loadgame(Gamestate *state) {
    FILE *file = fopen(SAVEGAME_FILE, "rb");
    if (!file) return 0;

    // load basic data
    fread(&state->width, sizeof(int), 1, file);
    fread(&state->height, sizeof(int), 1, file);
    fread(&state->score, sizeof(int), 1, file);
    fread(&state->victory, sizeof(int), 1, file);
    fread(&state->laseready, sizeof(int), 1, file);
    fread(&state->playerpos, sizeof(int), 1, file);
    fread(&state->i, sizeof(int), 1, file);
    fread(&state->direction, sizeof(char), 1, file);
    fread(&state->currentEnemies, sizeof(int), 1, file);
    fread(&state->drop, sizeof(int), 1, file);
    fread(&state->totalEnemies, sizeof(int), 1, file);

    // allocate world
    state->world = malloc(state->height * sizeof(char *));
    for (int i = 0; i < state->height; i++) {
        state->world[i] = malloc(state->width * sizeof(char));
    }

    // load world grid
    for (int y = 0; y < state->height; y++) {
        fread(state->world[y], sizeof(char), state->width, file);
    }

    fclose(file);
    return 1;
}
