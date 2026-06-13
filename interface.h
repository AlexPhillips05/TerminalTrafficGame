#ifndef INTERFACE_H
#define INTERFACE_H

#include "gameplay.h"

void printNumArgumentsError(void);
void printFileNameError(char* fileName);
void printInstructions(void);
void printCarCollisionMessage(int moveCount);
void printGoalReachedMessage(int moveCount);
void printMapArray(char** mapArray, int rowCount, int colCount, PLAYERPOSITION playerPosition, CARPOSITION carPosition);

#endif