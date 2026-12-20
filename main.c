#include <stdio.h>
#include <string.h>
#include <stdlib.h>
#include <time.h>
#include "dungeonRoom.h"
#include "game.h"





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
