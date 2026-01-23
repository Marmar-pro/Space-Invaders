/*
 * File: SpaceInvaders.h
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Header file containing game constants, structures, and function declarations
 *              for the Space Invaders game.
 */

#ifndef SPACEINVADERS_H
#define SPACEINVADERS_H

#include <stdio.h>
#include <conio.h>
#include <stdlib.h>
#include <windows.h>
#include <time.h>

// Constants
#define WIDTH 40
#define HEIGHT 23

// UI Messages
#define MSG_NO_SAVE "No saved game found!"
#define MSG_NEW_GAME "Starting new game..."
#define MSG_GAME_LOADED "Game loaded successfully!"
#define MSG_PAUSED "GAME PAUSED"
#define MSG_RESUME "1. Resume"
#define MSG_SAVE "2. Save Game"
#define MSG_SAVE_QUIT "3. Save and Quit"
#define MSG_QUIT "4. Quit without Saving"
#define MSG_CHOOSE "Choose option: "
#define MSG_TITLE "==   SPACE INVADERS GAME  =="
#define MSG_HOW_TO_PLAY "How to play:"
#define MSG_CONTROLS "a and d to move, space to shoot:"
#define MSG_PAUSE "and p to pause the game (and save if you want)"
#define MSG_CHARACTERS1 "You are ^, enemies are W"
#define MSG_CHARACTERS2 "Friendly lasers |, unfriendly lasers U"
#define MSG_NEW_GAME_OPTION "1. New Game"
#define MSG_LOAD_GAME_OPTION "2. Load Game"
#define MSG_EXIT_OPTION "3. Exit"
#define MSG_YOU_WIN "YOU WIN!"
#define MSG_GAME_OVER "GAME OVER!"
#define MSG_FINAL_SCORE "Final Score: %d\n"
#define MSG_PRESS_KEY "Press Q to exit...\n"


// Structure definition
typedef struct {
    int x;
    int y;
    int yi;
    char **world;   // 2D game grid [height][width]
    int width; //
    int height; //
    int score;
    int victory;
    int laseready;
    int enemyready;
    int playerpos;
    int i;
    char direction;
    int currentEnemies;
    int drop;
    char death;
    char player;
    char enemy;
    char playerslaser;
    char enemylaser;
    int totalEnemies;
} Gamestate;

// Function declarations
void printworld(Gamestate *state);
void showpausemenu(const Gamestate *state, int *quit);
void initializeNewGame(Gamestate *state);
int showMainMenu();
void EnemyLasersmove(Gamestate *state);
void endscreen(const Gamestate *state, int quit);
void gotoxy(int x, int y);
void hideCursor();
void clearInputBuffer(void);

#endif