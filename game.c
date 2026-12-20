#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "dungeonRoom.h"
#include "game.h"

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
