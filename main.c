/* Including predefined libraries*/
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>

/* Including header files */
#include "main.h"
#include "interface.h"
#include "gameplay.h"
#include "input.h"
#include "linkedList.h"

int main (int argc, char *argv[]){

    /* Checks that only one command line argument (excluding the executable name) was entered */
    if (argc == 2){

        /* Declaring variables, pointers and arrays */
        int rowCount, colCount;
        int ii;
        int carCollision, goalReached;
        int validMoveCheck;
        int moveCount;
        int intialPlayerRow, intialPlayerCol;
        int intialCarRow, intialCarCol;

        char playerInput;

        char* fileName;

        char** mapArray;

        PLAYERPOSITION playerPosition;
        GOALPOSITION goalPosition; 
        CARPOSITION carPosition;

        POSITIONDATA* positionData;
        POSITIONDATA* returnedData;
        POSITIONDATA* returnedData2;

        LINKEDLIST* list;

        FILE* file;

        /* Removes unnecessary/distracting terminal info and allows for cursor movement/reprinting of interface */
        system("clear");

        /* Store the file name in a variable */
        fileName = argv[1];
        /* Attempt to open the file to read */
        file = fopen(fileName, "r");

        /* This ensures that the rest of the program only runs if a valid file was opened */
        if (file != NULL){

            fscanf(file, "%d %d", &rowCount, &colCount);
            /*printf("Rows: %d, Cols: %d\n", rowCount, colCount);*/

            /* Add 2 to row and col count to allow for '*' border on all sides */
            rowCount = rowCount + 2;
            colCount = colCount + 2;

            /* Allocates memory for the array of pointers to rows */
            mapArray = (char**)malloc(sizeof(char*) * rowCount); 
            /* Allocates memory for each row */
            for(ii = 0; ii < rowCount; ii++){
                mapArray[ii] = (char*)malloc(sizeof(char) * colCount);
            }

            /*Sets the values of the intial locations for the map*/
            populateStartMapArray(mapArray, rowCount, colCount, file);

            /*Sets the values of the intial locations for all of the elemetns that "sit on top" of the map*/
            setPositions(mapArray, rowCount, colCount, &playerPosition, &goalPosition, &carPosition);

            /*Prints the map and instructions to the screen*/
            printMapArray(mapArray, rowCount, colCount, playerPosition, carPosition);
            printInstructions();
            /*printf("%d %d \n", carPosition.carRow, carPosition.carCol);*/

            /*Makes the player start position an empty space. Player is printed on to the map each time the print function is called*/
            intialPlayerRow = playerPosition.playerRow;
            intialPlayerCol = playerPosition.playerCol;
            mapArray[intialPlayerRow][intialPlayerCol] = ' ';

            /*Makes the car start position an empty space. Car is printed on to the map each time print function is called*/
            intialCarRow = carPosition.carRow;
            intialCarCol = carPosition.carCol;
            mapArray[intialCarRow][intialCarCol] = '.';

            /* Sets both checks to FALSE so that the loop will run */
            carCollision = FALSE;
            goalReached = FALSE;

            /*Sets moveCount to 0*/
            moveCount = 0;

            /*Creates the linked list*/
            list = createLinkedList();

            /*Creates a node for the intial positions of player and car*/
            positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
            positionData->playerRowPD = playerPosition.playerRow;
            positionData->playerColPD = playerPosition.playerCol;
            positionData->carRowPD = carPosition.carRow;
            positionData->carColPD = carPosition.carCol;
            positionData->carMarkerPD = carPosition.carMarker;
            insertStart(list, (void*) positionData);

            /* Loop will run until the player reaches the goal or collides with a car hence setting one of the checks to TRUE */
            while (carCollision == FALSE && goalReached == FALSE){

                /* Allows user to enter player movement input without having to press enter each time */
                disableBuffer();   
                scanf(" %c", &playerInput);
                enableBuffer();

                /* Set to FALSE and only changed to true if a valid move is entered */
                validMoveCheck = FALSE;

                /* Checks if W is pressed and runs corresponding  movement function*/
                if (playerInput == 'w'){
                    playerMoveUp(&playerPosition, &validMoveCheck, &moveCount);
                }
                /* Checks if a is pressed and runs corresponding  movement function */
                else if (playerInput == 'a'){
                    playerMoveLeft(&playerPosition, &validMoveCheck, &moveCount);
                }
                /* Checks if s is pressed and runs corresponding  movement function*/
                else if (playerInput == 's'){
                    playerMoveDown(&playerPosition, &validMoveCheck, &moveCount, rowCount);
                }
                /* Checks if d is pressed and runs corresponding  movement function*/
                else if (playerInput == 'd'){
                    playerMoveRight(&playerPosition, &validMoveCheck, &moveCount, colCount);
                }
                /* Checks if u is presses and that the list count is greater than 1 (more than just intial spawn positions in list) */
                else if (playerInput == 'u' && list->count > 1){

                    /*Remove and free the first node's memory as it contains the positions that the player and car are already at*/
                    returnedData = removeStart2(list);
                    free(returnedData);

                    /*Save the data of the new head/first node (contains the actual previous positions) to a variable and typecast it to my positions struct type*/
                    returnedData2 = (POSITIONDATA*) list->head->data;

                    /*Assign new position values corresponding to the player and car's previous positions*/
                    playerPosition.playerRow = returnedData2->playerRowPD;
                    playerPosition.playerCol = returnedData2->playerColPD;
                    carPosition.carRow = returnedData2->carRowPD;
                    carPosition.carCol = returnedData2->carColPD;
                    carPosition.carMarker = returnedData2->carMarkerPD;
                    /*Decrement the move counter by 1 as a move has been undone*/
                    moveCount = moveCount - 1;
                }

                /*As long as a valid move was entered and the player did not press undo the car locations will update*/
                if (validMoveCheck == TRUE && playerInput != 'u'){
                    /* Checks if the current state/direction of the car is > and runs the corresponding movement function */
                    if (carPosition.carMarker == '>'){
                        carMoveRight(mapArray, &carPosition);
                    }
                    /* Checks if the current state/direction of the car is ^ and runs the corresponding movement function */
                    else if (carPosition.carMarker == '^'){
                        carMoveUp(mapArray, &carPosition);
                    }
                    /* Checks if the current state/direction of the car is < and runs the corresponding movement function */
                    else if (carPosition.carMarker == '<'){
                        carMoveLeft(mapArray, &carPosition);
                    }
                    /* Checks if the current state/direction of the car is v and runs the corresponding movement function */
                    else if (carPosition.carMarker == 'v'){
                        carMoveDown(mapArray, &carPosition);
                    }
                }

                /* Add new player and car vlaues to positionData struct and then add this struct data to the linked list but only if a valid move that is not u was entered */
                if (validMoveCheck == TRUE && playerInput != 'u'){
                    positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
                    positionData->playerRowPD = playerPosition.playerRow;
                    positionData->playerColPD = playerPosition.playerCol;
                    positionData->carRowPD = carPosition.carRow;
                    positionData->carColPD = carPosition.carCol;
                    positionData->carMarkerPD = carPosition.carMarker;
                    insertStart(list, (void*) positionData);
                }

                /* Clears current array on terminal screen and then prints new updated map array and instructions*/
                system("tput cup 0 0");
                printMapArray(mapArray, rowCount, colCount, playerPosition, carPosition);
                printInstructions();

                /* Checks if the player has reached the goal and exits loop if yes. Loop continues if no */
                if (validMoveCheck == TRUE && goalPosition.goalRow == playerPosition.playerRow && goalPosition.goalCol == playerPosition.playerCol){
                    goalReached = TRUE;
                }
                /* Checks if the player has collides with the car and exits loop if yes. Loop continues if no */
                else if (validMoveCheck == TRUE && carPosition.carRow == playerPosition.playerRow && carPosition.carCol == playerPosition.playerCol){
                    carCollision = TRUE;
                }
            }

            /* Prints different message depending on if the player lost (collides with car) or won (reaches the goal) */
            if (carCollision == TRUE){
                printCarCollisionMessage(moveCount);
            }
            else if (goalReached == TRUE){
                printGoalReachedMessage(moveCount);
            }

            /* Free malloc'd map array */
            for(ii = 0; ii < rowCount; ii++){
                free(mapArray[ii]);
            }
            free(mapArray); 

            /*Free memory associated with the linked list used for the undo feature*/
            freeLinkedList(list, &freeData);
        }

        /* If an invalid file name was entered at the start then an error message is printed */
        else{
            printFileNameError(fileName);
        }
    }

    /* If an incorrect number of command line arguments is entered then an error message is printed */
    else{
        printNumArgumentsError();
    }

    return 0;
}