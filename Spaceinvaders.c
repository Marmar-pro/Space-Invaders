#include "spaceinvaders.h"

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
            if ((y + 1) % 2 == 0 && y < 9 && x > 4 && x < WIDTH - 5 && x % 2 == 0) {
                state->world[y][x] = 'W'; // enemy
                state->totalEnemies++;
            }
            else {
                state->world[y][x] = ' ';
            }
        }
    }
    state->world[HEIGHT - 1][state->playerpos] = '^'; // The player will start at on the second to last height and in the middle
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

void savegame(Gamestate *state){
    FILE *file = fopen("savegame.dat", "wb");
    if (file == NULL) {
        printf("Could not save the game!\n");
        return;
    }

    fwrite(state, sizeof(Gamestate), 1, file);
    fclose(file);

    system("cls");
    printf("\n\n\n          GAME SAVED!\n");
    printf("\n      Press any key to continue...\n");
    _getch();
}

int loadgame(Gamestate *state) {
    FILE *file = fopen("savegame.dat", "rb");
    if (file == NULL) {
        return 0;
    }
    fread(state, sizeof(Gamestate), 1, file);
    fclose(file);
    return 1;
}
void showpausemenu(Gamestate *state, int *quit) {
    system("cls");
    printf("\n\n\n          GAME PAUSED\n\n");
    printf("          1. Resume\n");
    printf("          2. Save Game\n");
    printf("          3. Save and Quit\n");
    printf("          4. Quit without Saving\n");
    printf("\n          Choose option: ");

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
    printf("          ==   SPACE INVADERS GAME  ==\n");
    printf("         How to play: \n");
    printf("         a and d to move, space to shoot: \n");
    printf("         and p to pause the game (and save if you want) \n\n");
    printf("         You are ^, enemies are W\n");
    printf("         Friendly lasers |, unfriendly lasers U\n\n");
    printf("          1. New Game\n");
    printf("          2. Load Game\n");
    printf("          3. Exit\n");
    printf("\n          Choose option: ");
    
    char choice = _getch();
    return choice;
}


void EnemyLasersmove(Gamestate *state) {
    for(int x = 0; x < WIDTH; x++){
        for(int y = HEIGHT - 1; y >= 0; y--){
            if (state->i % 2 == 0 && y < HEIGHT - 1 && state->world[y][x] == state->enemylaser) {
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
            } else if (state->i % 2 == 0 && y == HEIGHT - 1 && state->world[y][x] == state->enemylaser) {
                // Remove enemy lasers that reach the bottom
                state->world[y][x] = ' ';
            }
        }
    }   
}

void endscreen(Gamestate *state, int quit) {
    if (!quit) {
        system("cls");
        if (state->currentEnemies == 0) {
            printf("\n\n\n          YOU WIN!\n");
            printf("      Final Score: %d\n", state->score);
        } else {
            printf("\n\n\n          GAME OVER!\n");
            printf("      Final Score: %d\n", state->score);
        }
        printf("\n      Press any key to exit...\n");
        _getch();
    }
}