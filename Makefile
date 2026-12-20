RPSGo: main.o dungeonRoom.o game.o
        gcc main.o dungeonRoom.o game.o -o RPSGo

main.o: main.c dungeonRoom.h game.h
        gcc main.c -c

dungeonRoom.o: dungeonRoom.c dungeonRoom.h
        gcc dungeonRoom.c dungeonRoom.h -c

game.o: game.c game.h
        gcc game.c game.h -c

clean:
        rm *.o
        rm dungeonRoom.h.gch
        rm game.h.gch
        rm RPSGo
