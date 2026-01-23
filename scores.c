/*
 * File: scores.c
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Implementation of score persistence and sorting.
 */

#include "scores.h"
#include <stdio.h>
#include <stdlib.h>

#define SCORES_FILE "scores.dat"
#define MAX_SCORES 10

void addScore(int score) {
    FILE *file = fopen(SCORES_FILE, "r+b");

    int totalGames = 0;

    if (!file) {
        // file does not exist → create it
        file = fopen(SCORES_FILE, "w+b");
        if (!file) return;

        totalGames = 0;
        fwrite(&totalGames, sizeof(int), 1, file);
    } else {
        // read existing counter
        fread(&totalGames, sizeof(int), 1, file);
    }

    totalGames++;

    //  updated counter
    fseek(file, 0, SEEK_SET);
    fwrite(&totalGames, sizeof(int), 1, file);

    // move to end and write score
    fseek(file, 0, SEEK_END);

    PlayerStat p;
    p.score = score;
    p.gamesPlayed = totalGames;

    fwrite(&p, sizeof(PlayerStat), 1, file);
    fclose(file);
}


int compareScores(const void *a, const void *b) {
    PlayerStat *p1 = (PlayerStat *)a;
    PlayerStat *p2 = (PlayerStat *)b;
    return p2->score - p1->score; // sort descending
}

void showScoresSorted(void) {
    FILE *file = fopen(SCORES_FILE, "rb");
    if (!file) {
        printf("\nNo scores recorded yet.\n");
        return;
    }

    int totalGames;
    fread(&totalGames, sizeof(int), 1, file);

    PlayerStat *arr = NULL;
    int count = 0;
    PlayerStat temp;

    while (fread(&temp, sizeof(PlayerStat), 1, file)) {
        PlayerStat *newArr = realloc(arr, (count + 1) * sizeof(PlayerStat));
        if (!newArr) {
            free(arr);
            fclose(file);
            return;
        }
        arr = newArr;
        arr[count++] = temp;
    }
    fclose(file);

    qsort(arr, count, sizeof(PlayerStat), compareScores);

    printf("\n==============================\n");
    printf("        TOP 10 SCORES\n");
    printf("==============================\n");
    printf("Total games played: %d\n\n", totalGames);

    int limit = (count < MAX_SCORES) ? count : MAX_SCORES;

    for (int i = 0; i < limit; i++) {
        printf("%2d. Score: %-6d (game #%d)\n",
            i + 1,
            arr[i].score,
            arr[i].gamesPlayed);
    }

    free(arr);
}
