#include "utils.h"
#include "stdio.h"

int main () {

    struct Wordle {
        char secret[32];
        char *guess1;
        char *guess2;
        char *guess3;
        char *guess4;
        char *guess5;
        char *guess6;
    };

    struct Wordle wordle1;
    read("words.txt",5, wordle1.secret);
    printf("%s", wordle1.secret);

}
