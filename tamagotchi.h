#include <stdbool.h>
#include <time.h>

#ifndef TAMAGOTCHI_H
#define TAMAGOTCHI_H

// defines the states in the FSM, these are the tamagotchi's moods
typedef enum{
    IDLE,
    HAPPY,
    SLEEPY,
    HUNGRY,
    DEAD
} Mood_t;

// defines the tamagotchi type
typedef struct{
    char name[20];
    Mood_t prevMood;
    Mood_t curMood;
} Tamagotchi_t;

// state handler functions
void happyHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed);
void sleepyHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed);
void hungryHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed);
void deadHandler(Tamagotchi_t *myTamagotchi);
void idleHandler(Tamagotchi_t *myTamagotchi, char curInput,time_t *timeLastFed, bool *hatched);

// printing functions
void printTamagotchi(Tamagotchi_t *myTamagotchi);
void printHungryTamagotchi(Tamagotchi_t *myTamagotchi);
void printSleepyTamagotchi(Tamagotchi_t *myTamagotchi);
void printGrave();
void printDirections();

// handles the -h help dialog
void handleHelpDialog();

#endif // TAMAGOTCHI_H
