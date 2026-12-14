
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

// void read(char *file, int target, char *destination) {
//     char line[32];
//     FILE *f = fopen(file, "r");
//     int current = 1;
//     int flag = 0;
//     while (flag != 1 && fgets(line, sizeof(line), f) != NULL){
//         if (current >= target){
//             printf("Line %d: %s", current, line);
//             flag = 1;
//         }
//         if (strchr(line,'\n') != NULL){
//             current++;
//         }
//     }
//     strcpy(destination,line);
// }

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include "utils.h"

int load_random_word(struct Wordle *game, const char *filename) {
    FILE *file = fopen(filename, "r");
    if (file == NULL) {
        return 0; // Failed to open file
    }

    char words[100][32]; // Holds up to 100 words of max 31 chars
    int count = 0;

    // Read words one by one from the file
    while (count < 100 && fscanf(file, "%31s", words[count]) == 1) {
        count++;
    }
    fclose(file);

    if (count == 0) {
        return 0; // File was empty
    }

    // Pick a random index from 0 to count - 1
    int random_index = rand() % count;
    
    // Copy into struct and ensure it is uppercase
    strcpy(game->secret, words[random_index]);
    to_upper_str(game->secret);

    return 1; // Success
}

char **get_guess_address(struct Wordle *game, int try_num) {
    switch (try_num) {
        case 1: return &game->guess1;
        case 2: return &game->guess2;
        case 3: return &game->guess3;
        case 4: return &game->guess4;
        case 5: return &game->guess5;
        case 6: return &game->guess6;
        default: return NULL;
    }
}

void to_upper_str(char *str) {
    for (int i = 0; str[i]; i++) {
        str[i] = toupper((unsigned char)str[i]);
    }
}

void print_feedback(const char *secret, const char *guess) {
    int len = strlen(secret);
    int used[32] = {0};
    char status[32];

    for (int i = 0; i < len; i++) {
        if (guess[i] == secret[i]) {
            status[i] = 'G';
            used[i] = 1;
        } else {
            status[i] = '.';
        }
    }

    for (int i = 0; i < len; i++) {
        if (status[i] == 'G') continue;
        for (int j = 0; j < len; j++) {
            if (!used[j] && guess[i] == secret[j]) {
                status[i] = 'Y';
                used[j] = 1;
                break;
            }
        }
    }

    printf("  ");
    for (int i = 0; i < len; i++) {
        if (status[i] == 'G')      printf("[%c] ", guess[i]);
        else if (status[i] == 'Y') printf("(%c) ", guess[i]);
        else                       printf(" %c  ", guess[i]);
    }
    printf("\n");
}

void print_board(struct Wordle *game) {
    printf("\n--- BOARD ---\n");
    for (int i = 1; i <= 6; i++) {
        char **guess_ptr = get_guess_address(game, i);
        if (guess_ptr != NULL && *guess_ptr != NULL) {
            print_feedback(game->secret, *guess_ptr);
        } else {
            printf("   _   _   _   _   _\n");
        }
    }
    printf("-------------\n\n");
}

void cleanup_game(struct Wordle *game) {
    for (int i = 1; i <= 6; i++) {
        char **guess_ptr = get_guess_address(game, i);
        if (guess_ptr != NULL && *guess_ptr != NULL) {
            free(*guess_ptr);
            *guess_ptr = NULL;
        }
    }
}

