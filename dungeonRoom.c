#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "dungeonRoom.h"

char *stringTrimmer1(char *splitBy,char *tok, char *lineB){  //in room manip
        tok = strtok(lineB,splitBy); //the first split, returns the string saying what type of info it it
        return tok;
}

char *stringTrimmer2(char *splitBy,char *tok){  //in room manip
        tok = strtok(NULL,splitBy); //cleans up the data
        tok = strtok(tok,"\n");
        tok++;
        return tok;
}

int roomCounter(int roomCount, char *lineB, FILE *lineP, int sizeLineB){ //in room manip
        while(fgets(lineB,sizeLineB,lineP) != NULL){ //counts # of rooms
                char splitBy[] = ":";
                char *tok = strtok(lineB,splitBy); //identifies each room by seeing how many lines include the phrase -Room name-
                        if(strcmp("Room Name",tok)==0){
                                roomCount++;
                        }
        }
        return roomCount;//returns number of rooms
}

Room* roomMaker(char *lineB, int sizeLineB, FILE *lineP,Room *room, int count){  //in room manip
        while(fgets(lineB,sizeLineB,lineP) != NULL){//reads line until end of file
                char splitBy[] = ":";
                char *tok = stringTrimmer1(splitBy, tok, lineB);

                if(strcmp("Room Name",tok)==0){//identifies the type of info
                        tok = stringTrimmer2(splitBy,tok);
                        count++;
                        strcpy(room[count].name,tok);//adds room info to structure [rooms names seperated by the room count, that is how they are distinct structures]
                }
                else if(strcmp("Room Code",tok)==0){//does the same but for room code
                        tok = stringTrimmer2(splitBy,tok);
                        strcpy(room[count].id,tok);
                }
                else if(strcmp("Room Description",tok)==0){//does the same but for room desciption
                        tok = stringTrimmer2(splitBy,tok);
                        strcpy(room[count].description,tok);

                }
        }
        return room;//returns a room pointer that has all the rooms with the all the data

}


Room* dungeonMaker(Room *dungeonRoom, Room *room, int roomCount, int numMake){ //in room manip

        srand(time(NULL));
        for(int count = 0;count<numMake;count++){//randomly picks the room and assigns it to a new array
                int numChoice = (rand() % roomCount);
                strcpy(dungeonRoom[count].id,room[numChoice].id); //copys info from the random room to the room of the dungeon
                strcpy(dungeonRoom[count].name,room[numChoice].name);
                strcpy(dungeonRoom[count].description,room[numChoice].description);
        }
        printf("\n");
        return dungeonRoom;//returns a compleated dungeon pointer that we can walk through for the game

}
