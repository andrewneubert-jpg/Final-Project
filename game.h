#ifndef GAME_H
#define GAME_H
#include <stdio.h>
#include "dungeonRoom.h"

typedef struct Enemy{//struct for enemy data
        char name[100];//enemy name
        char odds[4][20];//holds the rock paper scissors
        char intro[500];//unique text for the intro

}  Enemy;

char playerChoice(char pick);
char enemyChoice(char enemyPick, char odds[4][20]);
char rps(char pChoice,char eChoice);
char battle(Enemy *enemy,int pick,FILE *scoreBoard,int roomNumber);
int enemyPick(Enemy *enemy,int enemyCount);
char scene(Room *dungeonRoom,int dungeonCount, Enemy *enemy, int enemyCount,FILE *scoreBoard);
void printScore(FILE *scoreLine,char *buffer,int sizeBuffer);

#endif
