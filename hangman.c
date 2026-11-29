#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_LEN 64

int main(void){

    char word[] = "PENELOPE";               // to guess
    char *wordIndex = word;                 // pointer for each letter

    int len = strlen(wordIndex);            // len = length of word

    char guessed[MAX_LEN] = {'!'};                      // status of guessing

    int lives = 10;
    char choice;
    char garbage;
    char buffer[MAX_LEN];

    system("cls");

    printf("\n");
    printf("Welcome to Hangman!\n");
    Sleep(500);
    printf("Please wait while we generate your word ");
    fflush(stdout);
    for (int i = 0; i < 3; i++){
        Sleep(1000);
        printf(". ");
        fflush(stdout);
    }
    Sleep(1000);
    printf("\r\033[K");
    /*
    printf("Your word is: ");
    for (int i = 0; i < len; i++){
        printf("_ ");
    }
    printf("\n");*/

    int dynamicLives = lives;
    /* REWORK OF LOOP LOGIC*/
    for (int i = lives; i > 0; i--){

        printf("Lives Left: ");
        for (int i = 0; i < dynamicLives; i++){         // This block shows the lives left   
            printf("* ");
        }
        printf("\n");

        printf("Your word is: ");
        for (int i = 0; i < len; i++){
            if (guessed[i] == wordIndex[i]){            // this block shows the status of the word
                printf("%c ", guessed[i]);
            } else printf("_ ");
        }
        printf("\n");

        printf("Make a choice: ");
        if (fgets(buffer, sizeof(buffer), stdin) != NULL){      // basically kung may laman ang input stream
            if (sscanf(buffer, " %c %c", &choice, &garbage)){
                printf("\x1b[3F\x1b[J");
                bool valid = 0;
                for (int i = 0; i < len; i++){
                    if (wordIndex[i] == choice){
                        guessed[i] = choice;                // checks if the letter is within the word
                        valid = 1;
                    } else {
                        continue;
                    }     
                }
                if (valid != 1){
                    dynamicLives -= 1;
                } 
            }    
        }
    }
    /*
    for (int i = 0; i < lives; i++){
        printf("Make a choice: ");
        if (fgets(buffer, sizeof(buffer), stdin) != NULL){      // basically kung may laman ang input stream
            if (sscanf(buffer, " %c %c", &choice, &garbage)){
                /* insert a feature to clear the screen and update if a letter was valid or not 
                printf("\x1b[2F\x1b[J");
                for (int i = 0; i < len; i++){
                    if (wordIndex[i] == choice){
                        guessed[i] = choice;
                    } else continue;
                }
                printf("Your word is: ");
                for (int i = 0; i < len; i++){
                    if (guessed[i] == wordIndex[i]){            // niceeee ang galing koooo
                        printf("%c ", guessed[i]);
                    } else printf("_ ");
                }
                printf("\n");
            }    
        }  
    }*/
    printf("\n");
}