#include <stdio.h>
#include <windows.h>
#include <time.h>

#define MIN_PLAYERS 2
#define MAX_PLAYERS 4

void printBoard(){

}

int main(){

    srand(time(NULL));

    printf("\nWelcome to Snakes and Ladders!\n");
    printf("Press enter to continue ");
    for (size_t i = 0; i < 3; i++){
        Sleep(1000);
        printf(". ");
    }
    printf("\x1b[2k");
    fflush(stdout);
    int c;
    while ((c = getchar()) != '\n' && c != EOF);
    printf("\x1b[1J\x1b[H");
    
    printf("\nNumber of players (2-4): ");
    fflush(stdout);
    char buffer[100];
    unsigned int numberOfPlayers, m;
    while(fgets(buffer, sizeof(buffer), stdin) != NULL){
        if ((sscanf(buffer, " %u %c", &numberOfPlayers, &c)) == 1){
            if (numberOfPlayers >= 2 && numberOfPlayers <= 4){
                break;
            } else printf("Please select an integer between 2 to 4: ");
        } 
        else printf("Input not an integer, try again: ");
    }
    // erases everything and resets cursor location
    printf("\x1b[1J\x1b[H"); 
    
    size_t playerPos[numberOfPlayers];
    size_t *playerPtr = playerPos;
    for (size_t i = 0; i < numberOfPlayers; i++){
        playerPos[i] = 0;
        //printf("Player %zu is at index %zu\n", i + 1, playerPos[i]);
    }
    
    int dice;
    for(size_t i = 0; i < numberOfPlayers; i++){
        printf("Player %zu's turn. Enter to roll.", i + 1);
        while ((c = getchar()) != '\n' && c != EOF);
        dice = (rand() % 6) + 1;
        playerPtr[i] = dice;
        printf("Dice rolls %d. Position updated.\n\n", playerPtr[i]);
    }

    return 0;
}

/*
    unsigned int board[10][10];
    int index = 100;
    for (size_t row = 0; row <= 9; row++){
        for (size_t col = 0; col <= 9; col++){
            if (row % 2 == 0){
                board[row][col] = index;
                index--;
            } else{
                board[row][col] = index;
                index++;
            }
            printf("%u\t", board[row][col]);
        }
        index -= (row % 2 == 0) ? 9 : 11;
        printf("\n");
    }
    */