
double start_time, end_time;

#include <stdio.h>
#include <stdlib.h>
#include <string.h>

void reverse_word(const char *word, char *reversed){
    int len = strlen(word);
    for (int i = 0; i < len; i++){
        reversed[i] = word[len-i-1];
    }
    reversed[len] = '\0';
    printf("Reversed word: %s\n", reversed);

}

int main(int argc, char *argv[]) {
    int i, j;
    char words[4][10] = {"ward", "draw", "nip", "Pinsky"};

    for ( i = 0; i < 4; i++){
        char reversed[10];
        reverse_word(words[i], reversed);
        printf("Original word: %s\n", words[i]);
        //printf("Semordnilap word: %s\n", words[i]);
        for (j = i + 1; j < 4; j++){
            if(strcmp(reversed, words[j]) == 0){
                printf("Semordnilap: %s <--> %s\n", words[i], words[j]);
            }
        }
    }
}