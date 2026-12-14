#ifndef UTILS_H
#define UTILS_H

struct Wordle {
    char secret[32];
    char *guess1;
    char *guess2;
    char *guess3;
    char *guess4;
    char *guess5;
    char *guess6;
};

// Function prototypes
char **get_guess_address(struct Wordle *game, int try_num);
void to_upper_str(char *str);
void print_feedback(const char *secret, const char *guess);
void print_board(struct Wordle *game);
void cleanup_game(struct Wordle *game);
int load_random_word(struct Wordle *game, const char *filename);

//void read(char *file, int target, char destination[]);

#endif
