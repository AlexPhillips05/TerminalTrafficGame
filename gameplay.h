#ifndef GAMEPLAY_H
#define GAMEPLAY_H

#define FALSE 0
#define TRUE 1

typedef struct playerPosition{

    int playerRow;
    int playerCol;
    char playerMarker;

} PLAYERPOSITION;

typedef struct goalPosition{

    int goalRow;
    int goalCol;
    /*char goalMarker;*/

} GOALPOSITION;

typedef struct carPosition{

    int carRow;
    int carCol;
    char carMarker;

} CARPOSITION;

typedef struct positionData{
    
    int playerRowPD;
    int playerColPD;
    int carRowPD;
    int carColPD;
    char carMarkerPD;

} POSITIONDATA;

void populateStartMapArray(char** mapArray, int rowCount, int colCount, FILE* file);
void setPositions(char** mapArray, int rowCount, int colCount, PLAYERPOSITION* playerPosition, GOALPOSITION* goalPosition, CARPOSITION* carPosition);
void fillPlayerPosition(char** mapArray, PLAYERPOSITION playerPosition, int roadCheck);

void playerMoveUp(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount);
void playerMoveLeft(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount);
void playerMoveDown(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount, int rowCount);
void playerMoveRight(PLAYERPOSITION* playerPosition, int* validMoveCheck, int* moveCount, int colCount);

void carMoveRight(char** mapArray, CARPOSITION* carPosition);
void carMoveUp(char** mapArray, CARPOSITION* carPosition);
void carMoveLeft(char** mapArray, CARPOSITION* carPosition);
void carMoveDown(char** mapArray, CARPOSITION* carPosition);

#endif