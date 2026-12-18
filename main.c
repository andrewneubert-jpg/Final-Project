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
                        //printf("\ndungeon room %d: %s\n",count+1,dungeonRoom[count].name);
                        //printf("left of %s: %s\n", dungeonRoom[count].name,dungeonRoom[count].west->name);
                }
                else{
                        //printf("dungeon room %d: %s <------ starting room\n",count,dungeonRoom[count].name);//I wanted it to print something slightly different for the first room (marking the first room)
                }
        }
	printf("\n");
        return dungeonRoom;

}

//<-------------------------------------------------------------------------------------------------------last of dungeon making functions]


typedef struct Enemy{
	char name[100];
	char odds[4][20];
	char intro[500];
	
}  Enemy;


char playerChoice(char pick){
	printf("*ROCK--PAPER--SCISSORS: ");
	char buffer[50];
        fgets(buffer,sizeof(buffer),stdin);
        char letter = buffer[0];

	if(letter == 'r' || letter == 'R'){
		pick = 'r';
                printf("*you picked rock\n");
		return pick;
        }
        else if(letter == 'p' || letter == 'P'){
                pick = 'p';
                printf("*you picked paper\n");
		return pick;
        }
        else if(letter == 's' || letter == 'S'){
                pick = 's';
                printf("*you picked scissors\n");
		return pick;
        }
        else{
		printf("\ninvalid input, try again\n");
		playerChoice(pick);
        }
}

char enemyChoice(char enemyPick, char odds[4][20]){
	int pick = rand()%4;
	enemyPick = odds[pick][0];
	if(enemyPick == 'r') printf("*enemy picked: rock\n");
	if(enemyPick == 'p') printf("*enemy picked: paper\n");
	if(enemyPick == 's') printf("*enemy picked: scissors\n");
	return enemyPick;
}

char rps(char pChoice,char eChoice){
	if(pChoice == eChoice){
		return 'd';
	}
	else if(pChoice == 'r' && eChoice == 's'){
		return 'w';
	}
	else if(pChoice == 'p' && eChoice == 'r'){
		return 'w';
	}
	else if(pChoice == 's' && eChoice == 'p'){
		return 'w';
	}
	else{
		return 'l';
	}
}

char battle(Enemy *enemy,int pick){

	printf("...\n%s",enemy[pick].intro);
	char gameOn = 't';
	int pScore = 0;
	int eScore = 0;
	while(gameOn == 't'){
		printf("%s is charging up for an attack\nWhat is your move?\n\n",enemy[pick].name);

        	char playerPick = playerChoice(playerPick);
        	char enemyPick = enemyChoice(enemyPick,enemy[pick].odds);
        	char result = rps(playerPick,enemyPick);

        	if(result == 'd'){
          	      	printf("*draw :(\n\n");
		      	printf("----------------- \n--SCORE--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
       		 }
        	else if(result == 'w'){
          	      	printf("*good hit\n\n");
		     	pScore++;
			printf("----------------- \n--SCORE--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
        	}
        	else if(result == 'l'){
			printf("*wrong choice\n\n");
			eScore++;
			printf("----------------- \n--SCORE--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
        	}

		if(pScore == 2){
			printf("----------------------------------------\nyou survived the fight....\n");
			return 'w';
		}
		if(eScore == 2){
			printf("you died....\n");
			return 'l';
		}
	}
}

int enemyPick(Enemy *enemy,int enemyCount){
	srand(time(NULL));
	int pick = rand()%enemyCount;
	return pick;
}


char scene(Room *dungeonRoom,int dungeonCount, Enemy *enemy, int enemyCount){
	Room *currentRoom = dungeonRoom;
       	for(int count = 0; count < dungeonCount; count++){
		printf("you are on floor %d, %s\n",count+1,currentRoom->name);
		printf("%s\n",dungeonRoom[count].description);
		int pick = enemyPick(enemy,enemyCount);
		char result = battle(enemy,pick);
		
		if(result == 'w'){
			currentRoom++;
			printf("you killed %s, on to the next floor\n----------------------------------------\n\n\n\n",enemy[pick].name);	
		}
		else if(result == 'l'){
			printf("you died...\n");
			return 'l';
		}
	}
	printf("you beat the dungeon, congrats\n");
	return 'w';
}


int main(){ 

        FILE *lineP = fopen("text.txt","r"); //[---------------------------------------------------------------sets up dungeon 
        int roomCount = 0;
        char lineB[900];
        roomCount = roomCounter(roomCount,lineB,lineP,sizeof(lineB)); //counts how many rooms are there
        rewind(lineP); //resets file line pointer, below is initial values
        Room *room;
        room = malloc(sizeof(Room)*(roomCount)); //gives size of array based off of how may rooms will be made
        int count  = -1;
        room = roomMaker(lineB, sizeof(lineB), lineP, room, count);
        int numMake = 5;

        Room *dungeonRoom;
        dungeonRoom = malloc(sizeof(Room)*numMake);//gives size of array based off of how many rooms are wanted
        dungeonRoom = dungeonMaker(dungeonRoom, room, roomCount, numMake); //makes dungeon
        fclose(lineP);//closes file --------------------------------------------------------------------------------------------]

	Enemy *enemy;
	int enemyCount = 5;
	enemy = malloc(sizeof(Enemy)*enemyCount);

	strcpy(enemy[0].name,"Bob");

	strcpy(enemy[0].odds[0],"s");//make code that reads the text
	strcpy(enemy[0].odds[1],"s");	
	strcpy(enemy[0].odds[2],"r");
	strcpy(enemy[0].odds[3],"p");

	strcpy(enemy[0].intro,"oh! Bob is there\nhi Bob! \nyou're gonna have to kill Bob you evil evil person\n\n");


	strcpy(enemy[1].name,"THE EVIL SLIME OF BOMBASTIC PROPORTIONS");

        strcpy(enemy[1].odds[0],"r");//make code that reads the text
        strcpy(enemy[1].odds[1],"r");
        strcpy(enemy[1].odds[2],"r");
        strcpy(enemy[1].odds[3],"r");

        strcpy(enemy[1].intro,"you look at your feet\nits not a bird...\nits not a plane...\n\nIT'S THE EVIL SLIME OF BOMBASTIC PROPORTIONS!!!\nthis one is evil so you dont have to feel bad killing it\n\n");

	strcpy(enemy[2].name,"Even Steven");

        strcpy(enemy[2].odds[0],"p");//make code that reads the text
        strcpy(enemy[2].odds[1],"p");
        strcpy(enemy[2].odds[2],"p");
        strcpy(enemy[2].odds[3],"r");

        strcpy(enemy[2].intro,"oh heyy Even Steven what up bud..\nok so I dont even know how he got here\nhe just kind of showed up\n...\njust fight him and get this over with\n\n");

	strcpy(enemy[3].name,"A Goat");

        strcpy(enemy[3].odds[0],"r");//make code that reads the text
        strcpy(enemy[3].odds[1],"r");
        strcpy(enemy[3].odds[2],"s");
        strcpy(enemy[3].odds[3],"s");

        strcpy(enemy[3].intro,"BAHHHHH!!n\baaaaaaaaaaaaaaahhhhhhhhhHHHHHHHHHhhhhh\n...\nBAH!\n\n");

	strcpy(enemy[4].name,"Three Rats in a Trenchcoat");

        strcpy(enemy[4].odds[0],"p");//make code that reads the text
        strcpy(enemy[4].odds[1],"p");
        strcpy(enemy[4].odds[2],"s");
        strcpy(enemy[4].odds[3],"p");

        strcpy(enemy[4].intro,"You see a man hunched over you\noh wait a minute\nITS THREE RATS IN A TRENCHCOAT\n\nisnt that so cool and inovative\nI trained them myself\n\n");

	
	
	scene(dungeonRoom,numMake,enemy,enemyCount);
		
	//need to make a free enemy one
        free(dungeonRoom); //clears up all space
        free(room);


return 0;
}
