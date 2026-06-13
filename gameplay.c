#include <stdio.h>
#include <stdlib.h>

#include "gameplay.h"

/*Sets the intial map by checking the number in the input file and assigning the map array the corressponding char*/
void populateStartMapArray(char** mapArray, int rowCount, int colCount, FILE* file){
    int r, c;
    int inputFileNum;
    for(r = 0; r < rowCount; r++){
        for(c = 0; c < colCount; c++){
            /* Makes border around playing area */
            if (r == 0 || r == rowCount-1 || c == 0 || c == colCount-1){
                mapArray[r][c] = '*';
            }
            else{
                /* Reads in the next char of the input file and selects the char based on what the number is */
                fscanf(file, "%d", &inputFileNum);
                if (inputFileNum == 0){
                    mapArray[r][c] = ' ';
                }
                else if (inputFileNum == 1){
                    mapArray[r][c] = '.';
                }
                else if (inputFileNum == 2){
                    mapArray[r][c] = '>';
                }
                else if (inputFileNum == 3){
                    mapArray[r][c] = 'P';
                    /*playerRow = r;*/
                    /*playerCol = c;*/
                }
                else if (inputFileNum == 4){
                    mapArray[r][c] = 'G';
                }
            }
        }
    }
    /*Close the file as it is no longer needed*/
    fclose(file);
}

/*Goes through the newly created map array and checks where the player, car and goal are located and stores these values in variables*/
void setPositions(char** mapArray, int rowCount, int colCount, PLAYERPOSITION* playerPosition, GOALPOSITION* goalPosition, CARPOSITION* carPosition){
    int r, c;
    /*Goes through every square of the 2d array*/
    for(r = 0; r < rowCount; r++){
        for(c = 0; c < colCount; c++){
            /*Sets row, col and marker values for the player*/
            if (mapArray[r][c] == 'P'){
                playerPosition->playerRow = r;
                playerPosition->playerCol = c;
                playerPosition->playerMarker = 'P';
            }
            /*Sets row and col values for the goal*/
            else if (mapArray[r][c] == 'G'){
                goalPosition->goalRow = r;
                goalPosition->goalCol = c;
            }
            /*Sets row, col and marker values for the car*/
            else if (mapArray[r][c] == '>'){
                carPosition->carRow = r;
                carPosition->carCol = c;
                carPosition->carMarker = '>';
            }
        }
    }
    /*Old debugging prints*/
    /*printf("Player row: %d, Player col: %d\n", playerPosition.playerRow, playerPosition.playerCol);*/
    /*printf("Goal row: %d, Goal col: %d\n", goalPosition.goalRow, goalPosition.goalCol);*/
    /*printf("Car row: %d, Car col: %d\n", carPosition->carRow, carPosition->carCol);*/
}

void playerMoveUp(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount){
    /* Makes sure the player can not go outside the bounds of the border */
    if (playerPosition->playerRow > 1){
        /* Moves the player up by adding 1 to their row value*/
        playerPosition->playerRow = playerPosition->playerRow - 1;
        /*Once moved validMoveCheck becomes true and a move is added to the move counter*/
        *validMoveCheck = TRUE;
        *moveCount = *moveCount + 1;
    }
}

void playerMoveLeft(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount){
    /* Makes sure the player can not go outside the bounds of the border */
    if (playerPosition->playerCol > 1){
        /* Moves the player left by subtracting 1 from their column value*/
        playerPosition->playerCol = playerPosition->playerCol - 1;
        /*Once moved validMoveCheck becomes true and a move is added to the move counter*/
        *validMoveCheck = TRUE;
        *moveCount = *moveCount + 1;
    }
}

void playerMoveDown(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount, int rowCount){
    /* Makes sure the player can not go outside the bounds of the border */
    if (playerPosition->playerRow < rowCount - 2){
        /* Moves the player down by adding 1 to their row value*/
        playerPosition->playerRow = playerPosition->playerRow + 1;
        /*Once moved validMoveCheck becomes true and a move is added to the move counter*/
        *validMoveCheck = TRUE;
        *moveCount = *moveCount + 1;
    }
}

void playerMoveRight(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount, int colCount){
    /* Makes sure the player can not go outside the bounds of the border */
    if (playerPosition->playerCol < colCount - 2){
        /* Moves the player right by adding 1 to their column value */
        playerPosition->playerCol = playerPosition->playerCol + 1;
        /*Once moved validMoveCheck becomes true and a move is added to the move counter*/
        *validMoveCheck = TRUE;
        *moveCount = *moveCount + 1;
    }
}

void carMoveRight(char** mapArray, CARPOSITION* carPosition){
    /*If there is road to the right of the car then move right*/
    if (mapArray[carPosition->carRow][carPosition->carCol + 1] == '.'){
        carPosition->carCol = carPosition->carCol + 1;
    }
    /*If there is no road to the right of the car but is road below the car then move down*/
    else if (mapArray[carPosition->carRow + 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow + 1;
        carPosition->carMarker = 'v';
    }
    /*If there is no road to the right of the car but is road above the car then move up*/
    else if (mapArray[carPosition->carRow - 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow - 1;
        carPosition->carMarker = '^';
    }
}

void carMoveUp(char** mapArray, CARPOSITION* carPosition){
    /*If there is road above the car then move up*/
    if (mapArray[carPosition->carRow - 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow - 1;
    }
    /*If there is no road above the car but is road to the right of the car then move right*/
    else if (mapArray[carPosition->carRow][carPosition->carCol + 1] == '.'){
        carPosition->carCol = carPosition->carCol + 1;
        carPosition->carMarker = '>';
    }
    /*If there is no road above the car but is road to the left of the car then move left*/
    else if (mapArray[carPosition->carRow][carPosition->carCol - 1] == '.'){
        carPosition->carCol = carPosition->carCol - 1;
        carPosition->carMarker = '<';
    }
}

void carMoveLeft(char** mapArray, CARPOSITION* carPosition){
    /*If there is road to the left of the car then move left*/
    if (mapArray[carPosition->carRow][carPosition->carCol - 1] == '.'){
        carPosition->carCol = carPosition->carCol - 1;
    }
    /*If there is no road to the left of the car but is road above the car then move up*/
    else if (mapArray[carPosition->carRow - 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow - 1;
        carPosition->carMarker = '^';
    }
    /*If there is no road to the left of the car but is road below the car then move down*/
    else if (mapArray[carPosition->carRow + 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow + 1;
        carPosition->carMarker = 'v';
    }
}

void carMoveDown(char** mapArray, CARPOSITION* carPosition){
    /*If there is road below the car then move down*/
    if (mapArray[carPosition->carRow + 1][carPosition->carCol] == '.'){
        carPosition->carRow = carPosition->carRow + 1;
    }
    /*If there is no road below the car but is road to the right of the car then move right*/
    else if (mapArray[carPosition->carRow][carPosition->carCol + 1] == '.'){
        carPosition->carCol = carPosition->carCol + 1;
        carPosition->carMarker = '>';
    }
    /*If there is no road below the car but is road to the left of the car then move left*/
    else if (mapArray[carPosition->carRow][carPosition->carCol - 1] == '.'){
        carPosition->carCol = carPosition->carCol - 1;
        carPosition->carMarker = '<';
    }
}