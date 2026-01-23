/*
 * File: scores.h
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Header file for score tracking and leaderboard functionality.
 */

#ifndef SCORES_H
#define SCORES_H

// UI Messages
#define MSG_NO_SCORES "No scores recorded yet.\n"
#define MSG_SCORES_HEADER "==============================\n        TOP 10 SCORES\n=============================="
#define MSG_TOTAL_GAMES "Total games played: %d\n\n"

typedef struct {
    int score;
    int gamesPlayed;
} PlayerStat;

void addScore(int score);
void showScoresSorted(void);

//comparator for unit tests
int compareScores(const void *a, const void *b);

#endif
