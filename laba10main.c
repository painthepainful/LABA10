#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include "utils.h"

int main() {
    // Seed the random number generator once at program startup
    srand((unsigned int)time(NULL));

    // Initialize all struct pointers to NULL
    struct Wordle game = { 0 };

    // Load a random word from words.txt
    if (!load_random_word(&game, "words.txt")) {
        printf("Error: Could not load words from words.txt\n");
        return 1;
    }

    int word_len = strlen(game.secret);
    char buffer[64];
    int won = 0;

    printf("=== C WORDLE ===\n");
    printf("Legend: [A] = Right spot | (A) = Wrong spot |  A  = Not in word\n");

    for (int try_num = 1; try_num <= 6; try_num++) {
        print_board(&game);

        while (1) {
            printf("Try %d/6 - Enter a %d-letter word: ", try_num, word_len);
            if (scanf("%63s", buffer) != 1) return 1;
            
            if ((int)strlen(buffer) == word_len) {
                break;
            }
            printf("Invalid length! Please enter exactly %d letters.\n", word_len);
        }

        to_upper_str(buffer);

        char **target_guess = get_guess_address(&game, try_num);

        if (target_guess != NULL) {
            *target_guess = malloc(word_len + 1);
            if (*target_guess == NULL) {
                printf("Memory allocation failed!\n");
                cleanup_game(&game);
                return 1;
            }
            strcpy(*target_guess, buffer);
        }

        if (strcmp(*target_guess, game.secret) == 0) {
            won = 1;
            print_board(&game);
            printf("Congratulations! You guessed '%s' in %d tries!\n", game.secret, try_num);
            break;
        }
    }

    if (!won) {
        print_board(&game);
        printf("Game Over! The secret word was: %s\n", game.secret);
    }

    cleanup_game(&game);
    return 0;
}
