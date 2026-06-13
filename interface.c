#include <stdio.h>

#include "gameplay.h"

/* Function to easily print the text below */
void printNumArgumentsError(void){
    printf("Error: Incorrect number of command-line arguments entered. Please enter the file name argument corresponding to: ./traffic <file_name>\n");
}

/* Function to easily print the text below */
void printFileNameError(char* fileName){
    printf("Error: the file \"%s\" does not exist\n", fileName);
}

/* Function to easily print the text below */
void printInstructions(void){
    printf("Avoid the moving car ('<', '^', '>' or 'v') and navigate your player (P) to the goal (G) by using the following commands:\n");
    printf(" - Press w to move up\n");
    printf(" - Press s to move down\n");
    printf(" - Press a to move left\n");
    printf(" - Press d to move right\n");
    printf(" - Press u to undo\n");
    printf(" - Press ctrl+c to quit\n");
}

/* Function to easily print the text below and tell the user how many moves they lost in*/
void printCarCollisionMessage(int moveCount){
    printf("-------------------------------\n");
    printf("Too bad, you lost in %d moves!\n", moveCount);
    printf("-------------------------------\n");
}

/* Function to easily print the text below and tell the user how many moves they won in*/
void printGoalReachedMessage(int moveCount){
    printf("-------------------------------------\n");
    printf("Congratulations, you won in %d moves!\n", moveCount);
    printf("-------------------------------------\n");
}

/* Goes through every row and column of the array and prints it's value */
void printMapArray(char** mapArray, int rowCount, int colCount, PLAYERPOSITION playerPosition, CARPOSITION carPosition){
    int r, c;
    for(r = 0; r < rowCount; r++){
        for(c = 0; c < colCount; c++){
            /*If r and c = player coordinates then print the player on to the map*/
            if (r == playerPosition.playerRow && c == playerPosition.playerCol){
                printf("%c", playerPosition.playerMarker);  
            } 
            /*If r and c = car coordinates then print the car on to the map*/
            else if (r == carPosition.carRow && c == carPosition.carCol){
                printf("%c", carPosition.carMarker);
            }
            /*Otherwise just print the usual map values*/
            else{
                printf("%c", mapArray[r][c]);
            }
        }
        printf("\n");
    }
    /*printf("\n");*/
}