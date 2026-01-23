#ifndef SCORES_H
#define SCORES_H

typedef struct {
    int score;
    int gamesPlayed;
} PlayerStat;

void addScore(int score);
void showScoresSorted(void);

//comparator for unit tests
int compareScores(const void *a, const void *b);

#endif
