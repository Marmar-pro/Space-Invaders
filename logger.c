#include "logger.h"
#include <stdio.h>
#include <time.h>
#include <stdlib.h>


static time_t startTime;

static void logOnExit(void) {
    FILE *file = fopen("game.log", "a");
    if (!file) return;

    time_t endTime = time(NULL);
    double seconds = difftime(endTime, startTime);

    fprintf(file, "Program ended. Runtime: %.2f seconds\n\n", seconds);
    fclose(file);
}

void initLogger(void) {
    FILE *file = fopen("game.log", "a");
    if (!file) return;

    startTime = time(NULL);

    fprintf(file, "Program started at %s", ctime(&startTime));
    fclose(file);

    atexit(logOnExit);
}
