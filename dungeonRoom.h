#ifndef DUNGEONROOM_H
#define DUNGEONROOM_H
#include <stdio.h>

typedef struct Room{ //making the structure
        char name[100];//probably gave a little bit more space than I need
        char id[50];
        char description[900];
} Room;

char *stringTrimmer1(char *splitBy,char *tok, char *lineB);
char *stringTrimmer2(char *splitBy,char *tok);
int roomCounter(int roomCount, char *lineB, FILE *lineP, int sizeLineB);
Room* roomMaker(char *lineB, int sizeLineB, FILE *lineP,Room *room, int count);
Room* dungeonMaker(Room *dungeonRoom, Room *room, int roomCount, int numMake);

#endif
