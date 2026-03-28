
CFLAGS = -g 
LDFLAGS = -lncurses -ltinfo


tamagotchi: main.o tamagotchi.o 
	gcc $(CFLAGS) main.o tamagotchi.o -o tamagotchi  $(LDFLAGS)

main.o: main.c tamagotchi.h
	gcc $(CFLAGS) -c main.c -o main.o
	
tamagotchi.o: tamagotchi.c tamagotchi.h
	gcc $(CFLAGS) -c tamagotchi.c -o tamagotchi.o
	
	
clean:
	rm -f tamagotchi *.o *.i *.s

