/* Goes through every row and column of the array and prints it's value */
void printMapArray(char** mapArray, int rowCount, int colCount){
    int r, c;
    for(r = 0; r < rowCount; r++){
        for(c = 0; c < colCount; c++){
            printf("%c", mapArray[r][c]);
        }
        printf("\n");
    }
    /*printf("\n");*/
}

/* Checks if W is pressed */
if (playerInput == 'w'){
    if (playerPosition.playerRow > 1){
        if (mapArray[playerPosition.playerRow-1][playerPosition.playerCol] == '.'){
            roadCheck = TRUE;
        }
        /* Sets the current player position to a '.' (dot) on even rows or a ' ' (clear space) on odd rows */
        fillPlayerPosition(mapArray, playerPosition, roadCheck);
        /* Moves the player up by adding 1 to their row value*/
        playerPosition.playerRow = playerPosition.playerRow - 1;
        validMoveCheck = TRUE;
    }
}
/* Checks if a is pressed */
else if (playerInput == 'a'){
    if (playerPosition.playerCol > 1){
        if (mapArray[playerPosition.playerRow][playerPosition.playerCol-1] == '.'){
            roadCheck = TRUE;
        }
        /* Sets the current player position to a '.' (dot) on even rows or a ' ' (clear space) on odd rows */
        fillPlayerPosition(mapArray, playerPosition, roadCheck);
        /* Moves the player left by subtracting 1 from their column value*/
        playerPosition.playerCol = playerPosition.playerCol - 1;
        validMoveCheck = TRUE;
    }
}
/* Checks if s is pressed */
else if (playerInput == 's'){
    if (playerPosition.playerRow < rowCount - 2){
        if (mapArray[playerPosition.playerRow+1][playerPosition.playerCol] == '.'){
            roadCheck = TRUE;
        }
        /* Sets the current player position to a '.' (dot) on even rows or a ' ' (clear space) on odd rows */
        fillPlayerPosition(mapArray, playerPosition, roadCheck);
        /* Moves the player down by adding 1 to their row value*/
        playerPosition.playerRow = playerPosition.playerRow + 1;
        validMoveCheck = TRUE;
    }
}
/* Checks if d is pressed */
else if (playerInput == 'd'){
    if (playerPosition.playerCol < colCount - 2){
        if (mapArray[playerPosition.playerRow][playerPosition.playerCol+1] == '.'){
            roadCheck = TRUE;
        }
        /* Sets the current player position to a '.' (dot) on even rows or a ' ' (clear space) on odd rows */
        fillPlayerPosition(mapArray, playerPosition, roadCheck);
        /* Moves the player right by adding 1 to their column value */
        playerPosition.playerCol = playerPosition.playerCol + 1;
        validMoveCheck = TRUE;
    }
}

/* Replaces the old player positation with a '.' or a ' ' */
void fillPlayerPosition(char** mapArray, PLAYERPOSITION playerPosition, int roadCheck){
    /* Change this so it properly replaces roads */
    if (roadCheck == TRUE){
        mapArray[playerPosition.playerRow][playerPosition.playerCol] = '.';
    }
    else{
        mapArray[playerPosition.playerRow][playerPosition.playerCol] = ' ';
    }
}

else if (mapArray[r][c] == '>'){
    carPosition->carRow = r;
    carPosition->carCol = c;
    carPosition->carMarker = '>';
}

/*Update car movement will go here*/
if (validMoveCheck == TRUE){
    if (carPosition.carMarker == ">"){
        if (mapArray[carPosition.carRow][carPosition.carCol + 1] == '.'){
            carPosition.carCol = carPosition.carCol + 1;
        }
    }
    else if (carPosition.carMarker == "^"){

    }
    else if (carPosition.carMarker == "<"){

    }
    else if (carPosition.carMarker == "v"){

    }

}

void carRight(char** mapArray, CARPOSITION* carPosition){
    if (mapArray[carPosition.carRow][carPosition.carCol + 1] == '.'){
        carPosition.carCol = carPosition.carCol + 1;
    }
    else if (mapArray[carPosition.carRow + 1][carPosition.carCol] == '.'){
        carPosition.carRow = carPosition.carRow + 1;
        carPosition.carMarker = 'v';
    }
    else if (mapArray[carPosition.carRow - 1][carPosition.carCol] == '.'){
        carPosition.carRow = carPosition.carRow - 1;
        carPosition.carMarker = '^';
    }
}

void carUp(char** mapArray, CARPOSITION* carPosition){}

/*CarLeft*/
void carLeft(char** mapArray, CARPOSITION* carPosition){}

/*CarDown*/
void carDown(char** mapArray, CARPOSITION* carPosition){}

if (validMoveCheck == TRUE && playerInput != 'u'){
    positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
    positionData->playerRowPD = playerPosition.playerRow;
    positionData->playerColPD = playerPosition.playerCol;
    positionData->carRowPD = carPosition.carRow;
    positionData->carColPD = carPosition.carCol;
    insertStart(list, (void*) positionData);
    free(positionData);
}

/*Creates a node for the intial positions of player and car*/
positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
positionData->playerRowPD = playerPosition.playerRow;
positionData->playerColPD = playerPosition.playerCol;
positionData->carRowPD = carPosition.carRow;
positionData->carColPD = carPosition.carCol;
positionData->carMarkerPD = carPosition.carMarker;
insertStart(list, (void*) positionData);

returnedData = removeStart2(list);
free(returnedData);
playerPosition.playerRow = returnedData->playerRowPD;
playerPosition.playerCol = returnedData->playerColPD;
carPosition.carRow = returnedData->carRowPD;
carPosition.carCol = returnedData->carColPD;
carPosition.carMarker = returnedData->carMarkerPD;
moveCount = moveCount - 1;

returnedData = removeStart2(list);
returnedData2 = removeStart2(list);
playerPosition.playerRow = returnedData2->playerRowPD;
playerPosition.playerCol = returnedData2->playerColPD;
carPosition.carRow = returnedData2->carRowPD;
carPosition.carCol = returnedData2->carColPD;
carPosition.carMarker = returnedData2->carMarkerPD;
free(returnedData);
free(returnedData2);
moveCount = moveCount - 1;

else if (playerInput == 'u' && list->count != 0){
    /*Only do the 2 removes for first one*/
    if (undoCheck == 1){
        returnedData = removeStart2(list);
        returnedData2 = removeStart2(list);
        playerPosition.playerRow = returnedData2->playerRowPD;
        playerPosition.playerCol = returnedData2->playerColPD;
        carPosition.carRow = returnedData2->carRowPD;
        carPosition.carCol = returnedData2->carColPD;
        carPosition.carMarker = returnedData2->carMarkerPD;
        free(returnedData);
        free(returnedData2);
        moveCount = moveCount - 1;
        undoCheck = 0;
    }
    else{
        returnedData = removeStart2(list);
        playerPosition.playerRow = returnedData->playerRowPD;
        playerPosition.playerCol = returnedData->playerColPD;
        carPosition.carRow = returnedData->carRowPD;
        carPosition.carCol = returnedData->carColPD;
        carPosition.carMarker = returnedData->carMarkerPD;
        free(returnedData);
        moveCount = moveCount - 1;
        if (playerPosition.playerRow == intialPlayerRow && playerPosition.playerCol == intialPlayerCol){
            undoCheck = 1;
        }
        if (list->count == 0){
            playerPosition.playerRow = intialPlayerRow;
            playerPosition.playerCol = intialPlayerCol;
            carPosition.carRow = intialCarRow;
            carPosition.carCol = intialCarCol;
        }
    }
}

else if (playerInput == 'u' && list->count != 0){
    /*Removes 2 nodes if it is the first undo in a chain of undos*/
    if (undoCheck == 1){
        returnedData = removeStart2(list);
        returnedData2 = removeStart2(list);
        playerPosition.playerRow = returnedData2->playerRowPD;
        playerPosition.playerCol = returnedData2->playerColPD;
        carPosition.carRow = returnedData2->carRowPD;
        carPosition.carCol = returnedData2->carColPD;
        carPosition.carMarker = returnedData2->carMarkerPD;
        free(returnedData);
        free(returnedData2);
        moveCount = moveCount - 1;
        undoCheck = 0;
    }
    /* Removes 1 node if it is not the first undo in a chain of undos */
    else{
        if (undoCheck2 == 1){
            list->count = list->count + 1;
        }
        undoCheck2 = 0;
        returnedData = removeStart2(list);
        playerPosition.playerRow = returnedData->playerRowPD;
        playerPosition.playerCol = returnedData->playerColPD;
        carPosition.carRow = returnedData->carRowPD;
        carPosition.carCol = returnedData->carColPD;
        carPosition.carMarker = returnedData->carMarkerPD;
        free(returnedData);
        moveCount = moveCount - 1;
        if (playerPosition.playerRow == intialPlayerRow && playerPosition.playerCol == intialPlayerCol && carPosition.carRow == intialCarRow && carPosition.carCol == intialCarCol){
            undoCheck = 1;
            positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
            positionData->playerRowPD = intialPlayerRow;
            positionData->playerColPD = intialPlayerCol;
            positionData->carRowPD = intialCarRow;
            positionData->carColPD = intialCarCol;
            positionData->carMarkerPD = '>';
            insertStart(list, (void*) positionData);
            list->count = list->count - 1;
            undoCheck2 = 1;
        }
    }
    /*Maybe print updates stuff here and restrict it below???*/
    /*Maybe take extra value from intials*/
}
/*If player goes back to intial then add node?*/

else if (playerInput == 'u' && list->count != 0){
    /*Removes 2 nodes if it is the first undo in a chain of undos*/
    if (undoCheck == 1){
        returnedData = removeStart2(list);
        returnedData2 = removeStart2(list);

        playerPosition.playerRow = returnedData2->playerRowPD;
        playerPosition.playerCol = returnedData2->playerColPD;
        carPosition.carRow = returnedData2->carRowPD;
        carPosition.carCol = returnedData2->carColPD;
        carPosition.carMarker = returnedData2->carMarkerPD;

        free(returnedData);
        free(returnedData2);

        moveCount = moveCount - 1;
        undoCheck = 0;
    }
    /* Removes 1 node if it is not the first undo in a chain of undos */
    else{
        if (undoCheck2 == 1){
            list->count = list->count + 1;
        }
        undoCheck2 = 0;
        returnedData = removeStart2(list);

        playerPosition.playerRow = returnedData->playerRowPD;
        playerPosition.playerCol = returnedData->playerColPD;
        carPosition.carRow = returnedData->carRowPD;
        carPosition.carCol = returnedData->carColPD;
        carPosition.carMarker = returnedData->carMarkerPD;

        free(returnedData);

        moveCount = moveCount - 1;

        if (playerPosition.playerRow == intialPlayerRow && playerPosition.playerCol == intialPlayerCol && carPosition.carRow == intialCarRow && carPosition.carCol == intialCarCol){
            undoCheck = 1;

            positionData = (POSITIONDATA*)malloc(sizeof(POSITIONDATA));
            positionData->playerRowPD = intialPlayerRow;
            positionData->playerColPD = intialPlayerCol;
            positionData->carRowPD = intialCarRow;
            positionData->carColPD = intialCarCol;
            positionData->carMarkerPD = '>';

            insertStart(list, (void*) positionData);

            list->count = list->count - 1;
            undoCheck2 = 1;
        }
    }
    /*Maybe print updates stuff here and restrict it below???*/
    /*Maybe take extra value from intials*/
}
/*If player goes back to intial then add node?*/

returnedData = removeStart2(list);
free(returnedData);
playerPosition.playerRow = list->head->data->playerRowPD;
playerPosition.playerCol = list->head->data->playerColPD;
carPosition.carRow = list->head->data->carRowPD;
carPosition.carCol = list->head->data->carColPD;
carPosition.carMarker = list->head->data->carMarkerPD;
moveCount = moveCount - 1;

void playerMoveRight(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount, int colCount){
    if (playerPosition->playerCol < colCount - 2){
        /* Moves the player right by adding 1 to their column value */
        playerPosition->playerCol = playerPosition->playerCol + 1;
        /*Once moved validMoveCheck becomes true and a move is added to the move counter*/
        *validMoveCheck = TRUE;
        *moveCount = *moveCount + 1;
    }
}

if (mapArray[carPosition.carRow][carPosition.carCol + 1] == '.'){
    carPosition.carCol = carPosition.carCol + 1;
}
else if (mapArray[carPosition.carRow + 1][carPosition.carCol] == '.'){
    carPosition.carRow = carPosition.carRow + 1;
    carPosition.carMarker = 'v';
}
else if (mapArray[carPosition.carRow - 1][carPosition.carCol] == '.'){
    carPosition.carRow = carPosition.carRow - 1;
    carPosition.carMarker = '^';
}

if (mapArray[carPosition.carRow - 1][carPosition.carCol] == '.'){
    carPosition.carRow = carPosition.carRow - 1;
}
else if (mapArray[carPosition.carRow][carPosition.carCol + 1] == '.'){
    carPosition.carCol = carPosition.carCol + 1;
    carPosition.carMarker = '>';
}
else if (mapArray[carPosition.carRow][carPosition.carCol - 1] == '.'){
    carPosition.carCol = carPosition.carCol - 1;
    carPosition.carMarker = '<';
}