#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>



//[--------------------------------------------------------------------------------this makes the dungeon---------->
typedef struct Room{ //making the structure
        char name[100];//probably gave a little bit more space than I need
        char id[50];
        char description[900];
        struct Room *north;
        struct Room *east;
        struct Room *south;
        struct Room *west;
} Room;

char *stringTrimmer1(char *splitBy,char *tok, char *lineB){  //in string manip
        tok = strtok(lineB,splitBy); //the first split, returns the string saying what type of info it it
        return tok;
}

char *stringTrimmer2(char *splitBy,char *tok){  //in string manip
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
        return roomCount;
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
                else if(strcmp("Room Code",tok)==0){
                        tok = stringTrimmer2(splitBy,tok);
                        strcpy(room[count].id,tok);
                }
                else if(strcmp("Room Description",tok)==0){
                        tok = stringTrimmer2(splitBy,tok);
                        strcpy(room[count].description,tok);

                }
        }
	return room;

}


Room* dungeonMaker(Room *dungeonRoom, Room *room, int roomCount, int numMake){ //in room manip

        srand(time(NULL));
        for(int count = 0;count<numMake;count++){//randomly picks the room and assigns it to a new array
                int numChoice = (rand() % roomCount);
                strcpy(dungeonRoom[count].id,room[numChoice].id); //copys infor from the random room to the room of the dungeon
                strcpy(dungeonRoom[count].name,room[numChoice].name);
                strcpy(dungeonRoom[count].description,room[numChoice].description);
                if(count != 0){
                        dungeonRoom[count].west = &dungeonRoom[count-1];// assigns east and west linking and prints the info as proof
                        dungeonRoom[count-1].east = &dungeonRoom[count];
                        //printf("right of %s: %s\n", dungeonRoom[count-1].name,dungeonRoom[count-1].east->name);
                        printf("\ndungeon room %d: %s\n",count+1,dungeonRoom[count].name);
                        //printf("left of %s: %s\n", dungeonRoom[count].name,dungeonRoom[count].west->name);
                }
                else{
                        printf("dungeon room %d: %s <------ starting room\n",count,dungeonRoom[count].name);//I wanted it to print something slightly different for the first room (marking the first room)
                }
        }
	printf("\n");
        return dungeonRoom;

}

//<-------------------------------------------------------------------------------------------------------last of dungeon making functions]


typedef struct Enemy{
	char name[100];
	char odds[4][20];
	
}  Enemy;








int main(int numFile, char **fileName){ //take in input from terminal

        FILE *lineP = fopen(fileName[1],"r"); //[---------------------------------------------------------------sets up dungeon 
        int roomCount = 0;
        char lineB[900];
        roomCount = roomCounter(roomCount,lineB,lineP,sizeof(lineB)); //counts how many rooms are there
        rewind(lineP); //resets file line pointer, below is initial values
        Room *room;
        room = malloc(sizeof(Room)*(roomCount)); //gives size of array based off of how may rooms will be made
        int count  = -1;
        room = roomMaker(lineB, sizeof(lineB), lineP, room, count);
        int numMake = 10;
        Room *dungeonRoom;
        dungeonRoom = malloc(sizeof(Room)*numMake);//gives size of array based off of how many rooms are wanted
        dungeonRoom = dungeonMaker(dungeonRoom, room, roomCount, numMake); //makes dungeon
        fclose(lineP);//closes file --------------------------------------------------------------------------------------------]
	


	//go to a room
	printf("you are in %s\n\n",dungeonRoom[0].name);
	//fight a guy in it
	int enemyCount = 1;
	Enemy *enemy;
	enemy = malloc(sizeof(Enemy)*enemyCount);

	strcpy(enemy[0].name,"Bob");
	printf("oh! %s is there\nhi %s! \nyou're gonna have to kill %s you evil evil person\n\n",enemy[0].name,enemy[0].name,enemy[0].name);
	strcpy(enemy[0].odds[0],"rock");
	strcpy(enemy[0].odds[1],"rock");	
	strcpy(enemy[0].odds[2],"paper");
	strcpy(enemy[0].odds[3],"scisors");
	
	printf("%s is charging up for an attack\nWhat is your move?\n\n ROCK -- PAPER -- SCISSORS",enemy[0].name);
	char buffer[50];
	fgets(buffer,sizeof(buffer),stdin);
	printf("you typed %s", buffer);
	

	



        free(dungeonRoom); //clears up all space
        free(room);


return 0;
}
