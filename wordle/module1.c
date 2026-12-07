#include "utils.h"
#include "stdio.h"
#include "string.h"

void read(char *file, int target, char *destination) {
    char line[32];
    FILE *f = fopen(file, "r");
    int current = 1;
    int flag = 0;
    while (flag != 1 && fgets(line, sizeof(line), f) != NULL){
        if (current >= target){
            printf("Line %d: %s", current, line);
            flag = 1;
        }
        if (strchr(line,'\n') != NULL){
            current++;
        }
    }

    strcpy(destination,line);
}

// int main() {
//     read("words.txt",5);
// }
