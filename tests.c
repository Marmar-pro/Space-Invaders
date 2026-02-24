/*
 * File: tests.c
 * Author: Martynas Cirtautas
 * Date: 2024-01-23
 * Version: 1.0
 * Description: Unit tests for game functionality including world initialization,
 *              save/load, and score sorting.
 */


#include <assert.h>
#include <stdio.h>
#include <stdlib.h>

#include "spaceinvaders.h"
#include "save.h"
#include "scores.h"

//test 1 - world allocation works
void test_initialize_world() {
    Gamestate state;
    initializeNewGame(&state);

    assert(state.world != NULL);
    assert(state.width > 0);
    assert(state.height > 0);

    for (int y = 0; y < state.height; y++) {
        assert(state.world[y] != NULL);
    }

    // cleanup
    for (int y = 0; y < state.height; y++) {
        free(state.world[y]);
    }
    free(state.world);

    printf("test_initialize_world PASSED\n");
}

//test 2 - save & load restores score
void test_save_load_score() {
    Gamestate state;
    initializeNewGame(&state);

    state.score = 1234;
    savegame(&state);

    // cleanup old state
    for (int y = 0; y < state.height; y++) {
        free(state.world[y]);
    }
    free(state.world);

    Gamestate loaded;
    int ok = loadgame(&loaded);
    assert(ok == 1);
    assert(loaded.score == 1234);

    // cleanup
    for (int y = 0; y < loaded.height; y++) {
        free(loaded.world[y]);
    }
    free(loaded.world);

    printf("test_save_load_score PASSED\n");
}

//test 3 - score sorting logic
void test_score_sorting() {
    PlayerStat arr[3] = {
        {100, 1},
        {300, 2},
        {200, 3}
    };

    qsort(arr, 3, sizeof(PlayerStat), compareScores);

    assert(arr[0].score == 300);
    assert(arr[1].score == 200);
    assert(arr[2].score == 100);

    printf("test_score_sorting PASSED\n");
}


int main(void) {
    printf("Running unit tests...\n\n");

    test_initialize_world();
    test_save_load_score();
    test_score_sorting();

    printf("\nALL TESTS PASSED\n");
    return 0;
}
