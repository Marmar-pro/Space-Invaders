/*
 * File: Spaceinvaders_main.c
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Main entry point for Space Invaders game.
 *              Handles game initialization, main game loop, and user input.
 */

#include "SpaceInvaders.h"
#include "save.h"
#include "scores.h"
#include "logger.h"


int main (){
    initLogger();
    Gamestate state;

    
    hideCursor(); //
    srand(time(NULL));
    //menu
    char menuchoice = showMainMenu();

    if (menuchoice == '1') {
        initializeNewGame(&state);
    } else if (menuchoice == '2') {
        if (!loadgame(&state)) {
            system("cls");
            printf("\n\n\n          No saved game found!\n");
            printf("          Starting new game...\n");
            Sleep(2000);
            initializeNewGame(&state);
        } else {
            state.player = '^';
            state.enemy = 'W';
            state.playerslaser = '|';
            state.enemylaser = 'U';
            state.death = 'X';


            system("cls");
            printf("\n\n\n          Game loaded successfully!\n");
            Sleep(1000);
        }
    } else {
        return 0; // Exit
    }
    
    int quit = 0;


    char buttonspress;


    // The loop to rule them all
    while (state.currentEnemies > 0 && state.victory && !quit) {
        int enemeyspeed = 1 + 10 * state.currentEnemies / state.totalEnemies; // enemy speed depends on how many still are alive
        state.laseready++;
    

        printworld(&state);


        // enemy laser

        EnemyLasersmove(&state);

        
        //enemy shooting
        for (int x = 0; x < state.width; x++) {
            for (int y = 0; y < state.height - 1; y++) {  // Changed to HEIGHT - 1
                if ((state.i % 5) == 0 && (state.world[y][x] == state.enemy) && (rand() % 15) > 12 && state.world[y+1][x] != state.playerslaser) {
                    int enemyready = 0;
                    for (int yi = y+1; yi < state.height; yi++){
                        if (state.world[yi][x] == state.enemy) {
                            enemyready = 0;
                            break;
                        }
                        enemyready = 1;
                    }
                    if (enemyready && y + 1 < state.height) {  // Added boundary check
                        state.world[y+1][x] = state.enemylaser;
                    }
                }
            }
        }

        //player laser

        for (int x = 0; x < state.width; x++) {    //
            for (int y = 0; y < state.height; y++) {  //
                if (y > 0 && state.world[y][x] == state.playerslaser && state.world[y-1][x] == state.enemy) {
                    state.world[y][x] = ' ';
                    state.world[y - 1][x] = state.death;
                    state.currentEnemies --;
                    state.score += 100;
                
                }else if (y > 0 && state.world[y][x] == state.playerslaser && state.world[y - 1][x] == state.enemylaser) {
                    state.world[y][x] = ' ';
                
                }else if (state.world[y][x] == state.playerslaser && y == 0){
                    state.world[y][x] = ' ';

                }else  if (state.world[y][x] == state.death) {
                    state.world[y][x] = ' ';
                
                }else if (state.world[y][x] == state.playerslaser && y> 0 && state.world[y - 1][x] == ' ') {
                    state.world[y][x] = ' ';
                    state.world[y - 1][x] = state.playerslaser;

                }
            }
        }
           // enemy movement

        if (state.i % enemeyspeed == 0) {
            int shouldChangeDirection = 0;
            if (state.direction == 'l') {
                for (int y = 0; y < state.height; y++) {
                    if (state.world[y][0] == state.enemy) {
                        shouldChangeDirection = 1;
                        break;
                    }
                }
            } else {
                for (int y = 0; y < state.height; y++) {
                    if (state.world[y][state.width - 1] == state.enemy) {
                        shouldChangeDirection = 1;
                        break;
                    }
                }
            }

            if (shouldChangeDirection) {
                state.drop = 1;
                state.direction = (state.direction == 'l') ? 'r' : 'l';
            }

            if (state.drop) {
                // Drop down one row
                for (int y = state.height - 1; y > 0; y--) {
                    for (int x = 0; x < state.width; x++) {
                        if (state.world[y-1][x] == state.enemy) {
                            state.world[y][x] = state.enemy;
                            state.world[y-1][x] = ' ';
                        }
                    }
                }
                state.drop = 0;  // Reset drop after moving down
            } else {
                // Move sideways 
                if (state.direction == 'l') {
                    for (int x = 0; x < state.width - 1; x++) {
                        for (int y = 0; y < state.height; y++) {
                            if (state.world[y][x+1] == state.enemy) {
                                state.world[y][x] = state.enemy;
                                state.world[y][x+1] = ' ';
                            }
                        }
                    }
                } else {
                    for (int x = state.width - 1; x > 0; x--) {
                        for (int y = 0; y < state.height; y++) {
                            if (state.world[y][x-1] == state.enemy) {
                                state.world[y][x] = state.enemy;
                                state.world[y][x-1] = ' ';
                            }
                        }
                    }
                }
            }
        
            // Check if enemies reached the bottom
            for (int x = 0; x < state.width; x++) {
                if (state.world[state.height - 1][x] == state.enemy) {
                    state.victory = 0;
                }
            }
        }
            //Player controlled moves
            
            // fix so that when you press a or d it doents continously keep going left or right 
            //until you press something else
            char buttonspress = '\0';
            if(kbhit()) {
                buttonspress = getch();
            }

            if (buttonspress == 'p' || buttonspress == 'P'){
                showpausemenu(&state, &quit);
            } else if (buttonspress == 'a' || buttonspress == 'A') {
                for (int x = 0; x < state.width - 1; x++){
                    if (state.world[state.height - 1][x + 1] == state.player) {
                        state.world[state.height - 1][x] =state.player;
                        state.world[state.height - 1][x + 1] = ' ';
                        state.playerpos = x; // update the location of the player
                        break;
                    }
                }
            }
            else if (buttonspress == 'd' || buttonspress == 'D') {
                for (int x = state.width - 1; x > 0; x--) {
                    if (state.world[state.height - 1][x - 1] == state.player) {
                        state.world[state.height - 1][x] =state.player;
                        state.world[state.height - 1][x - 1] = ' ';
                        state.playerpos = x;
                        break;
                    }
                }
            
            }else if (buttonspress == ' ') {

            int canshoot = 1;
            if (state.world[state.height - 2][state.playerpos] == state.enemylaser) {
                canshoot = 0;
            }
                
                if (state.laseready > 1 && state.victory && canshoot) {
                    state.world[state.height - 2][state.playerpos] =state.playerslaser;
                    state.laseready = 0;
                }
            }
            state.i++;
            Sleep(150);
        }
        // add a win and lose screen (complete)
        endscreen(&state, quit);

        for (int i = 0; i < state.height; i++) {
            free(state.world[i]);
        }
        free(state.world);

        return 0;
    }
    //printf("\nPress any key to exit...\n");
    //_getch(); // Waits for a key press before continuing
    //printWorld(world);