/*
 * File: SpaceInvaders.c
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Core game logic implementation including world rendering,
 *              game state management, and game mechanics.
 */

#include "spaceinvaders.h"
#include "save.h"
#include "scores.h"

void initializeNewGame(Gamestate *state) {
    // Initialize variables
    state->width = WIDTH; //
    state->height = HEIGHT;

    state->world = malloc(state->height * sizeof(char *));
    for (int i = 0; i < state->height; i++) {
        state->world[i] = malloc(state->width * sizeof(char)); //
    }

    state->score = 0;
    state->victory = 1;
    state->laseready = 1;
    state->playerpos = WIDTH / 2;
    state->i = 1;
    state->direction = 'l';
    state->drop = 0;
    state->totalEnemies = 0;

    state->player = '^';
    state->enemy = 'W';
    state->playerslaser = '|';
    state->enemylaser = 'U';
    state->death = 'X';
    
    // Create the world
    for (int x = 0; x < state->width; x++) {
        for (int y = 0; y < state->height; y++){
            if ((y + 1) % 2 == 0 && y < 9 && x > 4 && x < state->width - 5 && x % 2 == 0) {
                state->world[y][x] = 'W'; // enemy
                state->totalEnemies++;
            }
            else {
                state->world[y][x] = ' ';
            }
        }
    }
    state->world[state->height - 1][state->playerpos] = '^'; // The player will start at on the second to last height and in the middle
    state->currentEnemies = state->totalEnemies;
}
//
void gotoxy(int x, int y) {     // Moves the console cursor to position (x, y). This decides where the next printf() will start printing
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
}
//
void hideCursor() {          //Hides the blinking cursor in the console window.
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 1;    //cursor size
    info.bVisible = FALSE;  //hide cursor
    SetConsoleCursorInfo(GetStdHandle(STD_OUTPUT_HANDLE), &info);
}



void printworld(Gamestate *state) {
    gotoxy(0, 0);
    printf("SCORE: %-10d\n", state->score); //
    printf("\n");
        
    for (int y = 0; y< state->height; y++){
        printf("|");

        for (int x = 0; x < state->width; x++) {
            printf("%c", state->world[y][x]);
        }
        printf("|");
        printf("%*s\n", 60, "");
    }
}

void showpausemenu(const Gamestate *state, int *quit) {
    system("cls");
    printf("\n\n\n          %s\n\n", MSG_PAUSED);
    printf("          %s\n", MSG_RESUME);
    printf("          %s\n", MSG_SAVE);
    printf("          %s\n", MSG_SAVE_QUIT);
    printf("          %s\n", MSG_QUIT);
    printf("\n          %s", MSG_CHOOSE);

    char pick = _getch();

    switch(pick) {
        case '1':
            break;
        case '2':
            savegame(state);
            break;
        case '3':
            savegame(state);
            *quit = 1;
            break;
        case '4':
            *quit = 1;
            break;
    }
}


int showMainMenu() {
    system("cls");
    printf("\n\n\n");
    printf("          %s\n", MSG_TITLE);
    printf("         %s\n", MSG_HOW_TO_PLAY);
    printf("         %s\n", MSG_CONTROLS);
    printf("         %s\n\n", MSG_PAUSE);
    printf("         %s\n", MSG_CHARACTERS1);
    printf("         %s\n\n", MSG_CHARACTERS2);
    printf("          %s\n", MSG_NEW_GAME_OPTION);
    printf("          %s\n", MSG_LOAD_GAME_OPTION);
    printf("          %s\n", MSG_EXIT_OPTION);
    printf("\n          %s", MSG_CHOOSE);
    
    char choice = _getch();
    return choice;
}


void EnemyLasersmove(Gamestate *state) {
    for (int x = 0; x < state->width; x++){
        for (int y = state->height - 1; y >= 0; y--){
            if (state->i % 2 == 0 && y < state->height - 1 && state->world[y][x] == state->enemylaser) {
                if (state->world[y+1][x] == state->player) {
                    // Game over
                    state->world[y+1][x] = state->death;
                    state->world[y][x] = ' ';
                    state->victory = 0;
                } else if (state->world[y+1][x] == ' ') {
                    // Move laser down
                    state->world[y+1][x] = state->enemylaser;
                    state->world[y][x] = ' ';
                } else if (state->world[y+1][x] == state->playerslaser) {
                    // Players laser disappears
                    state->world[y+1][x] = state->enemylaser;
                    state->world[y][x] = ' ';
                } else {
                    state->world[y][x] = ' ';
                }
            } else if (state->i % 2 == 0 && y == state->height - 1 && state->world[y][x] == state->enemylaser) {
                // Remove enemy lasers that reach the bottom
                state->world[y][x] = ' ';
            }
        }
    }   
}

void clearInputBuffer(void) {
    while (_kbhit()) {
        _getch();
    }
}


void endscreen(const Gamestate *state, int quit) {
    if (quit) {
            return;
    }

    system("cls");

    if (state->currentEnemies == 0) {
        printf("\n\n\n          %s\n", MSG_YOU_WIN);
    } else {
        printf("\n\n\n          %s\n", MSG_GAME_OVER);
    }

    printf("      ");
    printf(MSG_FINAL_SCORE, state->score);

    addScore(state->score);
    showScoresSorted();

    /* IMPORTANT PART */
    clearInputBuffer();   // <-- flush old inputs

    printf("\nPress Q to exit...\n");

    char key;
    do {
        key = _getch();
    } while (key != 'q' && key != 'Q');
}
