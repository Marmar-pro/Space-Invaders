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
void showpausemenu(Gamestate *state, int *quit);
void initializeNewGame(Gamestate *state);
int showMainMenu();
void EnemyLasersmove(Gamestate *state);
void endscreen(Gamestate *state, int quit);
void gotoxy(int x, int y);
void hideCursor();
#endif