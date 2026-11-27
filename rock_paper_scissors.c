/* This is my first personal project in C
        A Rock Paper Scissors Game in the terminal.
    Requirements: The game must go on until the user exits ('0')
*/

#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#include <windows.h>
#include <conio.h>

void decider(int user, int computer){    
    if (user == computer){
        printf("DRAW\n\n");
    } else {
        switch (user)
        {
        case 1:
            if (computer == 2){
                printf("LOST\n");
            } else if (computer == 3){
                printf("WON\n");
            }
            break;
        case 2:
            if (computer == 1){
                printf("WON\n");
            } else if (computer == 3){
                printf("LOST\n");
            }
            break;
        case 3:
            if (computer == 1){
                printf("LOST\n");
            } else if (computer == 2){
                printf("WON\n");
            }
            break;
        default:
            break;
        }
        printf("\n");
    }
    
}


int main(void){
    system("cls");

    int user = 0;
    int computer = 0;
    char* choices[] = {"ROCK", "PAPER", "SCISSORS"};
    srand(time(NULL));

    for (;;){
        printf("\n\n\n\t\t\t\t\tWELCOME TO ROCK PAPER SCISSORS!\t\t\t\t\t\n");
        printf("\t\t\t\t(1 - Rock | 2 - Paper | 3 - Scissors | 0 - Quit)\t\t\t\t\t\n\n\n");
        printf("\t\t\t\t\t\tMake a choice: ");

        scanf("%d", &user);
        
        if (user == 0){
            printf("\n\n\t\t\t\t\t\t  Game Ended.");
            return 0;
        }

        if (user != 1 && user != 2 && user != 3){
            continue;
        }
        
        
        Sleep(100);
        printf("\n\t\t\t\t\t\t  Loading ");
        fflush(stdout);
        for (int i = 0; i < 3; i++){
            Sleep(1000);
            printf(". ");
            fflush(stdout);
        }
        
        printf("\r%*s\r", 80, "");  // for clearing the Loading ...

        computer = rand() % 3 + 1;

        printf("\t\t\t\t================================================\n");
        printf("\t\t\t\t\tGame Result: \t");
        //printf("test%d %d", user, computer);
        decider(user, computer);
        printf("\t\t\t\t\tYou:\t\t%s\n", choices[user - 1]);
        printf("\t\t\t\t\tComputer:\t%s\n", choices[computer - 1]);
        printf("\t\t\t\t================================================\n\n");
        printf("\t\t\t\t\tPress ANY key to continue...\n");
        
        _getch();
        system("cls");
    }
}