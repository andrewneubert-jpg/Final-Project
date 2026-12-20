#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>




typedef struct Room{ //making the structure
        char name[100];//probably gave a little bit more space than I need
        char id[50];
        char description[900];
} Room;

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

//<-------------------------------------------------------------------------------------------------------last of dungeon making functions]


typedef struct Enemy{//struct for enemy data
        char name[100];//enemy name
        char odds[4][20];//holds the rock paper scissors
        char intro[500];//unique text for the intro

}  Enemy;


char playerChoice(char pick){//gets the choice the player makes
        printf("\033[31mROCK\033[0m--\033[31mPAPER\033[0m--\033[31mSCISSORS\033[0m: ");//displays the options //colors are there as well
        char buffer[50];
        fgets(buffer,sizeof(buffer),stdin);
        char letter = buffer[0];

        if(letter == 'r' || letter == 'R'){//cap sensitive
                pick = 'r';//im having rock be r, paper be p and scissors be s. I then compare them using if statements
                printf("You picked \033[31mrock\033[0m\n");
                return pick;
        }
        else if(letter == 'p' || letter == 'P'){
                pick = 'p';
                printf("You picked \033[31mpaper\033[0m\n");
                return pick;
        }
        else if(letter == 's' || letter == 'S'){
                pick = 's';
                printf("You picked \033[31mscissors\033[0m\n");
                return pick;
        }
        else{
                printf("\n\033[31mInvalid input, try again\033[0m\n");
                playerChoice(pick);//code to loop again if there is an invalid inpus
        }
}

char enemyChoice(char enemyPick, char odds[4][20]){//randomly picks the enemys based on their personal 1/4 odds
        int pick = rand()%4;
        enemyPick = odds[pick][0];
        if(enemyPick == 'r') printf("Enemy picked: \033[31mrock\033[0m\n");//prints what they picked so the player can see
        if(enemyPick == 'p') printf("Enemy picked: \033[31mpaper\033[0m\n");
        if(enemyPick == 's') printf("Enemy picked: \033[31mscissors\033[0m\n");
        return enemyPick;//returns what the enemy picks
}

char rps(char pChoice,char eChoice){//compares what the player and enemy pick
        if(pChoice == eChoice){//very efficient if statements, minimal lines
                return 'd';//returns d for draw
        }
        else if(pChoice == 'r' && eChoice == 's'){
                return 'w';//return w for player win
        }
        else if(pChoice == 'p' && eChoice == 'r'){
                return 'w';
        }
        else if(pChoice == 's' && eChoice == 'p'){
                return 'w';
        }
        else{
                return 'l';//returns l for player lose
        }
}

char battle(Enemy *enemy,int pick,FILE *scoreBoard,int roomNumber){//this handels all of the rps battle

        printf("...\n%s",enemy[pick].intro);//prints the enemy intro
        char gameOn = 't';
        int pScore = 0;
        int eScore = 0;
        int moves = 0;
        while(gameOn == 't'){//this while loop runs for the duration of a win by two rock paper scissors game
                printf("\033[35m%s\033[0m is charging up for an attack\nWhat is your move?\n\n",enemy[pick].name);

                char playerPick = playerChoice(playerPick);//gets the player choice
                char enemyPick = enemyChoice(enemyPick,enemy[pick].odds);//gets the enemy choice
                char result = rps(playerPick,enemyPick);//compares them and sees if player gets a point
                moves++;//move counter for score later

                if(result == 'd'){//prints the score, because its a draw there is no change to score
                        printf("\033[36mDraw :(\033[0m\n\n");
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                 }
                else if(result == 'w'){//player gets a point, prints score
                        printf("\033[32mGood hit\033[0m\n\n");
                        pScore++;
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                }
                else if(result == 'l'){//enemy gets a point, prints score
                        printf("\033[31mWrong choice\033[0m\n\n");
                        eScore++;
                        printf("----------------- \n--\033[34mSCORE\033[0m--\nyou: %d | enemy: %d\n----------------- \n\n",pScore,eScore);
                }

                if(pScore == 2){//if the player has two points the match ends and the player wins and goes to the next room
                        fprintf(scoreBoard,"Room %d: you killed %s in %d moves\n",roomNumber,enemy[pick].name,moves);//writes to a file saying how many moves it took to beat a character
                        printf("----------------------------------------\nYou survived the fight....\n");
                        return 'w';//returns win
                }
                if(eScore == 2){//if the enemy has two points the match ends and the player loses and the game is over
                        fprintf(scoreBoard,"Room %d: you got killed by %s\n",roomNumber,enemy[pick].name);//writes to a file saying what enemy killed you
                        printf("\033[31mYou died....\033[0m\n");
                        return 'l';//returns loss
                }
        }
}

int enemyPick(Enemy *enemy,int enemyCount){//picks what enemy the player will be fighting
        srand(time(NULL));
        int pick = rand()%enemyCount;//picks a number 0-enemy count-1(4) (inclusive), will randomly pick an array number
        return pick;//that number will be used in the rest of the battle to say what enemy and what odds will be used
}


char scene(Room *dungeonRoom,int dungeonCount, Enemy *enemy, int enemyCount,FILE *scoreBoard){//this function says what room you are in and activates the battle functions
        Room *currentRoom = dungeonRoom;//sets up a pointer that can be added to to go to the next room
        for(int count = 0; count < dungeonCount; count++){//function runs until it goes through all the rooms of the player loses
                printf("You are on \033[34mfloor %d\033[0m, %s\n",count+1,currentRoom->name);//says what floor you are on and the name of the floor
                printf("%s\n",dungeonRoom[count].description);//prints the description
                int pick = enemyPick(enemy,enemyCount);//gets the array number of the enemy for this battle
                char result = battle(enemy,pick,scoreBoard,count+1);//does the battle, will get a w or an l

                if(result == 'w'){//go to the next room
                        currentRoom++;//changes pointer to next room
                        if(count == dungeonCount-1){// this if statement is here so that when beat the last floor it wont say that you will go to the next one
                        printf("You \033[31killed\033[0m %s\n----------------------------------------\n",enemy[pick].name);
                        }
                        else{
                        printf("You \033[31mkilled\033[0m \033[36m%s\033[0m, on to the next floor\n----------------------------------------\n\n\n\n",enemy[pick].name);
                        }
                }
                else if(result == 'l'){//if you lose the battle the game is over
                        return 'l';
                }
        }
        printf("\033[32mYou beat the dungeon, congrats\033[0m\n");//if the for loop is completed then you beat all of the floors and this print statement says that you won the game
        return 'w';
}

void printScore(FILE *scoreLine,char *buffer,int sizeBuffer){//this prints the the score sheet and show what the player did on the run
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

        int numMake = 10;//how many rooms in the dungeon I want
        Room *dungeonRoom;//makes a dungeon room array(pointed)
        dungeonRoom = malloc(sizeof(Room)*numMake);//gives size of array based off of how many rooms are wanted
        dungeonRoom = dungeonMaker(dungeonRoom, room, roomCount, numMake); //makes dungeon
        fclose(lineP);//closes file --------------------------------------------------------------------------------------------]

        Enemy *enemy;//makes an enemy array
        int enemyCount = 5;//how many enemys I want
        enemy = malloc(sizeof(Enemy)*enemyCount);//enemys dynamacly allocated

        strcpy(enemy[0].name,"Bob");//hardcoded enemys to game, this one has the name

        strcpy(enemy[0].odds[0],"s");//there are 4 odds, these will be randomly picked, here scissors has a 50% chance if being picked and rock and paper both have 25%
        strcpy(enemy[0].odds[1],"s");
        strcpy(enemy[0].odds[2],"r");
        strcpy(enemy[0].odds[3],"p");

        strcpy(enemy[0].intro,"Oh! Bob is there\nHi Bob! \nYou're gonna have to kill Bob you evil evil person\n\n");//intro for the enemy//the other three enemys follow the same structure


        strcpy(enemy[1].name,"THE EVIL SLIME OF BOMBASTIC PROPORTIONS");

        strcpy(enemy[1].odds[0],"r");
        strcpy(enemy[1].odds[1],"r");
        strcpy(enemy[1].odds[2],"r");
        strcpy(enemy[1].odds[3],"r");

        strcpy(enemy[1].intro,"You look at your feet\nIt's not a bird...\nIt's not a plane...\n\nIT'S THE EVIL SLIME OF BOMBASTIC PROPORTIONS!!!\nThis one is evil so you dont have to feel bad killing it\n\n");

        strcpy(enemy[2].name,"Even Steven");

        strcpy(enemy[2].odds[0],"p");
        strcpy(enemy[2].odds[1],"p");
        strcpy(enemy[2].odds[2],"p");
        strcpy(enemy[2].odds[3],"r");

        strcpy(enemy[2].intro,"Oh heyy Even Steven what up bud..\nOk so I dont even know how he got here\nHe just kind of showed up\n...\nJust fight him and get this over with\n\n");

        strcpy(enemy[3].name,"A Goat");

        strcpy(enemy[3].odds[0],"r");
        strcpy(enemy[3].odds[1],"r");
        strcpy(enemy[3].odds[2],"s");
        strcpy(enemy[3].odds[3],"s");

        strcpy(enemy[3].intro,"BAHHHHH!!\nbaaaaaaaaaaaaaaahhhhhhhhhHHHHHHHHHhhhhh\n...\nBAH!\n\n");

        strcpy(enemy[4].name,"Three Rats in a Trenchcoat");

        strcpy(enemy[4].odds[0],"p");
        strcpy(enemy[4].odds[1],"p");
        strcpy(enemy[4].odds[2],"r");
        strcpy(enemy[4].odds[3],"p");

        strcpy(enemy[4].intro,"You see a man hunched over you\nOh wait a minute\nITS THREE RATS IN A TRENCHCOAT\n\nIsn't that so cool and inovative\nI trained them myself\n\n");


        FILE *scoreBoard = fopen("score.txt","w");//makes a file that will be writen to that will show how many moves it took to beat each enemy
        fprintf(scoreBoard,"Hero's Journey:\n");
        scene(dungeonRoom,numMake,enemy,enemyCount,scoreBoard);//this function cascades to run the whole game
        fclose(scoreBoard);//closes the writen file
        printf("\n");
        FILE *scoreBoard2 = fopen("score.txt","r");//opens the file in read mode to print it out
        char scoreBuffer[50];
        printScore(scoreBoard2,scoreBuffer,sizeof(scoreBuffer));//prints it
        fclose(scoreBoard);

        free(enemy);//frees up everything
        free(dungeonRoom);
        free(room);


return 0;
}
