#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <windows.h>

#define MAX_LEN 64

void tab(int num){
    for (int i = 0; i < num; i++){printf("\t");}
}

void hangman(int iteration){
    char *asciiArt[] = {
        "88                                                                                      ",
        "88                                                                                      ",
        "88                                                                                      ",
        "88,dPPYba,  ,adPPYYba, 8b,dPPYba,   ,adPPYb,d8 88,dPYba,,adPYba,  ,adPPYYba, 8b,dPPYba, ",
        "88P'    \"8a \"\"     `Y8 88P'   `\"8a a8\"    `Y88 88P'   \"88\"    \"8a \"\"     `Y8 88P'   `\"8a",
        "88       88 ,adPPPPP88 88       88 8b       88 88      88      88 ,adPPPPP88 88       88",
        "88       88 88,    ,88 88       88 \"8a,   ,d88 88      88      88 88,    ,88 88       88",
        "88       88 `\"8bbdP\"Y8 88       88  `\"YbbdP\"Y8 88      88      88 `\"8bbdP\"Y8 88       88",
        "                                    aa,    ,88                                          ",
        "                                     \"Y8bbdP\"                                            ",
    };
    for (int i = 0; i < iteration; i++){
        printf("\033[0;31m%s\033[0m\n", asciiArt[i]);
    }
}

int main(void){
    // clears the terminal
    system("cls");

    //      GAME TERMINAL INTERFACE
    printf("========================================================================================\n");
    printf("|                                                                                      |\n");
    printf("|                                   WELCOME TO HANGMAN!                                |\n");
    printf("|                                                                                      |\n");
    printf("|                                                                                      |\n");
    printf("|                                                                                      |\n");
    printf("========================================================================================\n");
    printf("\r\033[3A\033[25C");
    printf("Please wait while we generate your word ");
    fflush(stdout);
    for (int i = 0; i < 3; i++){
        Sleep(1000);
        printf(". ");
        fflush(stdout);
    }
    Sleep(1000);
    printf("\r\033[20C");
    printf("\t      Game is ready. Start guessing!          ");
    printf("\n\n\n");
    
    // sscan and fgets helpers
    char garbage;
    char buffer[MAX_LEN];

    // tracking variables
    int strike = 0;
    int lives = 10;
    char choice;

    // primary arrays and pointers
    char word[] = "PENELOPE";               
    char *wordIndex = word;                 
    char guessed[MAX_LEN] = {'!'};
    
    // utility
    int len = strlen(wordIndex);  

    while (lives != 0){

        // prints the hangman as soon as there is a strike
        if (strike != 0){
            hangman(strike);
        }

        // prints the current lives
        printf("Lives: ");
        for (int i = 0; i < lives; i++){          
            printf("* ");
        }
        printf("\n");

        // shows the current status of guessing
        printf("Your word is: ");
        for (int i = 0; i < len; i++){
            if (guessed[i] == wordIndex[i]){         
                printf("%c ", guessed[i]);
            } else printf("_ ");
        }
        printf("\n");

        // prompts the user to make a choice
        printf("Type a letter: ");
        // checks if the character is valid/correct
        if (fgets(buffer, sizeof(buffer), stdin) != NULL){      
            if (sscanf(buffer, " %c %c", &choice, &garbage)){
                // cleaning the terminal as necessary
                for (int i = 0; i < 3 + strike; i++){
                    printf("\x1b[1F\x1b[J");
                }
                printf("\x1b[J");
                
                // if the character matches, the status of the word is updated
                bool valid = 0;
                for (int i = 0; i < len; i++){
                    if (wordIndex[i] == choice){
                        guessed[i] = choice;                
                        valid = 1; // flag if the character was valid
                    }
                }

                // if invalid, MINUS one to lives
                if (valid != 1){
                    lives -= 1;                     
                    strike += 1;
                }
            }    
        }
        // game winning scenario
        for (int i = 0; i < len; i++){
            if (wordIndex[i] == guessed[i] && strlen(guessed) == strlen(wordIndex)){        // the guessed word has to match and have the same length
                printf("Game won!");
                return 0;
            }
        }
        // game lose if lives reaches 0
        if (lives == 0){
            printf("Game over!");
            return 0;
        }
    }
    printf("\n");

}