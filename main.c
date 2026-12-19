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
                //if(count != 0){
                  //      dungeonRoom[count].west = &dungeonRoom[count-1];// assigns east and west linking and prints the info as proof
                    //    dungeonRoom[count-1].east = &dungeonRoom[count];
                        //printf("right of %s: %s\n", dungeonRoom[count-1].name,dungeonRoom[count-1].east->name);
                        //printf("\ndungeon room %d: %s\n",count+1,dungeonRoom[count].name);
                        //printf("left of %s: %s\n", dungeonRoom[count].name,dungeonRoom[count].west->name);
               // }
                //else{
                        //printf("dungeon room %d: %s <------ starting room\n",count,dungeonRoom[count].name);//I wanted it to print something slightly different for the first room (marking the first room)
                //}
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
        printf("\033[31mROCK\033[0m--\033[31mPAPER\033[0m--\033[31mSCISSORS\033[0m: ");
        char buffer[50];
        fgets(buffer,sizeof(buffer),stdin);
        char letter = buffer[0];

        if(letter == 'r' || letter == 'R'){
                pick = 'r';
                printf("You picked \033[31mrock\033[0m\n");
                return pick;
        }
        else if(letter == 'p' || letter == 'P'){
                pick = 'p';
                printf("*You picked \033[31mpaper\033[0m\n");
                return pick;
        }
        else if(letter == 's' || letter == 'S'){
                pick = 's';
                printf("*You picked \033[31mscissors\033[0m\n");
                return pick;
        }
        else{
                printf("\n\033[31mInvalid input, try again\033[0m\n");
                playerChoice(pick);
        }
}

char enemyChoice(char enemyPick, char odds[4][20]){
        int pick = rand()%4;
        enemyPick = odds[pick][0];
        if(enemyPick == 'r') printf("Enemy picked: \033[31mrock\033[0m\n");
        if(enemyPick == 'p') printf("Enemy picked: \033[31mpaper\033[0m\n");
        if(enemyPick == 's') printf("Enemy picked: \033[31mscissors\033[0m\n");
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

char battle(Enemy *enemy,int pick,FILE *scoreBoard,int roomNumber){

        printf("...\n%s",enemy[pick].intro);
        char gameOn = 't';
        int pScore = 0;
        int eScore = 0;
        int moves = 0;
        while(gameOn == 't'){
                printf("\033[35m%s\033[0m is charging up for an attack\nWhat is your move?\n\n",enemy[pick].name);

                char playerPick = playerChoice(playerPick);
                char enemyPick = enemyChoice(enemyPick,enemy[pick].odds);
                char result = rps(playerPick,enemyPick);
                moves++;

                if(result == 'd'){
                        printf("\033[36mDraw :(\033[0m\n\n");
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                 }
                else if(result == 'w'){
                        printf("\033[32mGood hit\033[0m\n\n");
                        pScore++;
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                }
                else if(result == 'l'){
                        printf("\033[31mWrong choice\033[0m\n\n");
                        eScore++;
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                }

                if(pScore == 2){
                        fprintf(scoreBoard,"Room %d: you killed %s in %d moves\n",roomNumber,enemy[pick].name,moves);
                        printf("----------------------------------------\nYou survived the fight....\n");
                        return 'w';
                }
                if(eScore == 2){
                        fprintf(scoreBoard,"Room %d: you got killed by %s\n",roomNumber,enemy[pick].name);
                        printf("\033[31mYou died....\033[0m\n");
                        return 'l';
                }
        }
}

int enemyPick(Enemy *enemy,int enemyCount){
        srand(time(NULL));
        int pick = rand()%enemyCount;
        return pick;
}


char scene(Room *dungeonRoom,int dungeonCount, Enemy *enemy, int enemyCount,FILE *scoreBoard){
        Room *currentRoom = dungeonRoom;
        for(int count = 0; count < dungeonCount; count++){
                printf("You are on \033[34mfloor %d\033[0m, %s\n",count+1,currentRoom->name);
                printf("%s\n",dungeonRoom[count].description);
                int pick = enemyPick(enemy,enemyCount);
                char result = battle(enemy,pick,scoreBoard,count+1);

                if(result == 'w'){
                        currentRoom++;
                        if(count == dungeonCount-1){
                        printf("You \033[31killed\033[0m %s\n----------------------------------------\n",enemy[pick].name);
                        }
                        else{
                        printf("You \033[31mkilled\033[0m \033[36m%s\033[0m, on to the next floor\n----------------------------------------\n\n\n\n",enemy[pick].name);
                        }
                }
                else if(result == 'l'){
                        return 'l';
                }
        }
        printf("\033[32mYou beat the dungeon, congrats\033[0m\n");
        return 'w';
}

void printScore(FILE *scoreLine,char *buffer,int sizeBuffer){
        while(fgets(buffer,sizeBuffer,scoreLine) != NULL){
                printf("%s",buffer);
        }
}

int main(){

        FILE *lineP = fopen("text.txt","r"); //[---------------------------------------------------------------sets up dungeon
        int roomCount = 0;
        char lineB[900];
        roomCount = roomCounter(roomCount,lineB,lineP,sizeof(lineB)); //counts how many rooms are there
        rewind(lineP); //resets file line pointer, below is initial values
        Room *room;
        room = malloc(sizeof(Room)*(roomCount)); //gives size of array based off of how may rooms will be made
        int count = -1;
        room = roomMaker(lineB, sizeof(lineB), lineP, room, count);
        int numMake = 10;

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

        strcpy(enemy[0].intro,"Oh! Bob is there\nHi Bob! \nYou're gonna have to kill Bob you evil evil person\n\n");


        strcpy(enemy[1].name,"THE EVIL SLIME OF BOMBASTIC PROPORTIONS");

        strcpy(enemy[1].odds[0],"r");//make code that reads the text
        strcpy(enemy[1].odds[1],"r");
        strcpy(enemy[1].odds[2],"r");
        strcpy(enemy[1].odds[3],"r");

        strcpy(enemy[1].intro,"You look at your feet\nIt's not a bird...\nIt's not a plane...\n\nIT'S THE EVIL SLIME OF BOMBASTIC PROPORTIONS!!!\nThis one is evil so you dont have to feel bad killing it\n\n");

        strcpy(enemy[2].name,"Even Steven");

        strcpy(enemy[2].odds[0],"p");//make code that reads the text
        strcpy(enemy[2].odds[1],"p");
        strcpy(enemy[2].odds[2],"p");
        strcpy(enemy[2].odds[3],"r");

        strcpy(enemy[2].intro,"Oh heyy Even Steven what up bud..\nOk so I dont even know how he got here\nHe just kind of showed up\n...\nJust fight him and get this over with\n\n");

        strcpy(enemy[3].name,"A Goat");

        strcpy(enemy[3].odds[0],"r");//make code that reads the text
        strcpy(enemy[3].odds[1],"r");
        strcpy(enemy[3].odds[2],"s");
        strcpy(enemy[3].odds[3],"s");

        strcpy(enemy[3].intro,"BAHHHHH!!\nbaaaaaaaaaaaaaaahhhhhhhhhHHHHHHHHHhhhhh\n...\nBAH!\n\n");

        strcpy(enemy[4].name,"Three Rats in a Trenchcoat");

        strcpy(enemy[4].odds[0],"p");//make code that reads the text
        strcpy(enemy[4].odds[1],"p");
        strcpy(enemy[4].odds[2],"r");
        strcpy(enemy[4].odds[3],"p");

        strcpy(enemy[4].intro,"You see a man hunched over you\nOh wait a minute\nITS THREE RATS IN A TRENCHCOAT\n\nIsn't that so cool and inovative\nI trained them myself\n\n");


        FILE *scoreBoard = fopen("score.txt","w");
        fprintf(scoreBoard,"Hero's Journey:\n");
        scene(dungeonRoom,numMake,enemy,enemyCount,scoreBoard);
        fclose(scoreBoard);
        printf("\n");
        FILE *scoreBoard2 = fopen("score.txt","r");
        char scoreBuffer[50];
        printScore(scoreBoard2,scoreBuffer,sizeof(scoreBuffer));
        fclose(scoreBoard);

        free(enemy);
        free(dungeonRoom); //clears up all space
        free(room);


return 0;
}
