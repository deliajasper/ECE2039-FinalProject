#include <stdio.h>
#include <stdbool.h>
#include "tamagotchi.h"
#include <time.h>
#include <ncurses.h>

// STATES: Idle, Happy, Sleepy, Hungry, Dead
// KEYBOARD INPUT: Idle, Happy, Sleepy
// TIME: Hungry, Dead

// handles the happy state
void happyHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed) {
    // checker for hunger and death timer
    time_t now = time(NULL);
    if (difftime(now, *timeLastFed) > 60.0 && myTamagotchi->curMood != DEAD && myTamagotchi->curMood != HUNGRY) {
      myTamagotchi->prevMood = myTamagotchi->curMood;
      myTamagotchi->curMood = HUNGRY;
      printw("%s is getting hungry!\n", myTamagotchi->name);
    }
    else if (difftime(now, *timeLastFed) > 180.0 && myTamagotchi->curMood == HUNGRY && myTamagotchi->curMood != DEAD){
        myTamagotchi->prevMood = myTamagotchi->curMood;
        myTamagotchi->curMood = DEAD;
    }
    
    // prints prompt message
    printw("Your Tamagotchi is happy! What would you like to do with them?\n");
    printw("Press F to feed them.\nPress P to play with them.\n");

    // handles input, moves state and/or hunger timer based on user input
    if (curInput != 0) {
        if (curInput == 'F' || curInput == 'f') {
            printw("You fed your Tamagotchi! They are now happy.\n");
            myTamagotchi->prevMood = myTamagotchi->curMood;
            myTamagotchi->curMood = HAPPY;
            *timeLastFed = time(NULL); // resets hunger timer 
        }
        else if (curInput == 'P' || curInput == 'p') {
            printw("You played with your Tamagotchi! They are now sleepy.\n");
            myTamagotchi->prevMood = myTamagotchi->curMood;
            myTamagotchi->curMood = SLEEPY;
        }
        else{
            printw("Invalid input. Please try again.\n");
        }
    }
}

void sleepyHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed) {
    // checker for hunger and death timer
    time_t now = time(NULL);
    if (difftime(now, *timeLastFed) > 60.0 && myTamagotchi->curMood != DEAD && myTamagotchi->curMood != HUNGRY) {
      myTamagotchi->prevMood = myTamagotchi->curMood;
      myTamagotchi->curMood = HUNGRY;
      printw("%s is getting hungry!\n", myTamagotchi->name);
    }
    else if (difftime(now, *timeLastFed) > 180.0 && myTamagotchi->curMood == HUNGRY && myTamagotchi->curMood != DEAD){
        myTamagotchi->prevMood = myTamagotchi->curMood;
        myTamagotchi->curMood = DEAD;
    }
        
    // prints prompt message
    printw("Your Tamagotchi is sleepy! They would like to rest.\n");
    printw("Press R to rest with them.\n");

    // handles input, moves state and/or hunger timer based on user input
    if (curInput != 0) {
        if (curInput == 'R' || curInput == 'r') {
            printw("You rested with your Tamagotchi! They are now happy.\n");
            myTamagotchi->prevMood = myTamagotchi->curMood;
            myTamagotchi->curMood = HAPPY;
        }
        else if (curInput == 'F' || curInput == 'f') {
            printw("You fed your Tamagotchi! They are still sleepy.\n");
            *timeLastFed = time(NULL); // resets hunger timer 
        }
        else{
            printw("Invalid input. Please try again.\n");
        }
    }
}

void hungryHandler(Tamagotchi_t *myTamagotchi, char curInput, time_t *timeLastFed) {

    // checker for death timer   
   time_t now = time(NULL);
    if (difftime(now, *timeLastFed) > 180.0) {
        myTamagotchi->prevMood = myTamagotchi->curMood;
        myTamagotchi->curMood = DEAD;
        return; 
    }
        
    // prints prompt message
    printw("Your Tamagotchi is hungry! They would like to eat.\n");
    printw("Press F to feed them.\n");
    
    // handles input, moves state and hunger timer based on user input
    if (curInput == 'F' || curInput == 'f') {
        printw("You fed your Tamagotchi! They are now happy.\n");
        myTamagotchi->prevMood = myTamagotchi->curMood;
        myTamagotchi->curMood = HAPPY;
        *timeLastFed = time(NULL); // resets hunger timer 
    }
    else{
        printw("They are still hungry. Feed them soon!\n");
    }
}

void deadHandler(Tamagotchi_t *myTamagotchi){
    // prints death message
    printw("Your Tamagotchi was hungry for too long. They have unfortunately passed away.\n");
    printw("\nPress any key to continue...\n");
}

void idleHandler(Tamagotchi_t *myTamagotchi, char curInput,time_t *timeLastFed, bool *hatched) {

    // if this is the first start of the game (not after death)
    if (myTamagotchi->prevMood != DEAD) {
        // handles screen printing for welcome screen
        erase();
        printDirections();
        printw("\nPress H to hatch your Tamagotchi.\n");
        refresh();

        // handles hatching tamagotchi
        if (curInput == 'H' || curInput == 'h') {
            // Temporarily blocks to read name from user, then assign name
            echo();
            nodelay(stdscr, FALSE);
            printw("Congratulations! Name your Tamagotchi: ");
            refresh();
            getnstr(myTamagotchi->name, sizeof(myTamagotchi->name) - 1);
            noecho();
            nodelay(stdscr, TRUE);

            // update variables and state machine
            myTamagotchi->prevMood = IDLE;
            myTamagotchi->curMood = HAPPY;
            *hatched = true;
            *timeLastFed = time(NULL);

        }
        // screen timeout
        timeout(100);
    }
    else{ // if this is the game after a death has happened
        // handles screen printing for restart welcome screen
        erase();
        printw("\nWe are sorry for your loss. Would you like to hatch another to continue, or quit?\n");
        printw("\nPress H to hatch your Tamagotchi.\n");
        printw("\nPress Q to quit.\n");
        // if they want to hatch again, execute the hatch the same way as above
        if (curInput == 'H' || curInput == 'h') {
            // temporarily blocks to read name from user, then assigns name
            echo();
            nodelay(stdscr, FALSE);
            printw("Congratulations! Name your Tamagotchi: ");
            refresh();
            getnstr(myTamagotchi->name, sizeof(myTamagotchi->name) - 1);
            noecho();
            nodelay(stdscr, TRUE);

            // update variables and state machine
            myTamagotchi->prevMood = IDLE;
            myTamagotchi->curMood = HAPPY;
            *hatched = true;
            *timeLastFed = time(NULL);

        }
        // handle game quitting
        else if (curInput == 'Q' || curInput == 'q') {
            return;
        }

    }
}

void printDirections(){
    // prints the general directions for the game
    printw("Welcome to owning a Tamagotchi!\n");
    printw("Your goal is to keep your Tamagotchi alive and happy for as long as possible.\n");
    printw("You can interact with your Tamagotchi by feeding them, playing with them, or resting with them.\n");
    printw("Press F to feed your Tamagotchi, P to play with them, and R to rest with them.\n");
    printw("Be careful! If you neglect your Tamagotchi for too long, they may become hungry and eventually die.\n");
    printw("Good luck and have fun!\n");
}

// prints happy tamagotchi avatar
void printTamagotchi(Tamagotchi_t *myTamagotchi) {
    printw("Name: %s\n", myTamagotchi->name);
    printw("   _____    \n");
    printw("  /     \\  \n");
    printw(" | ^   ^ |  \n");
    printw(" |  \\U/  | \n");
    printw("  \\ ._. /  \n");
    printw("  |     |   \n");
    printw("  (_) (_)   \n");
}

// prints hungry tamagotchi avatar
void printHungryTamagotchi(Tamagotchi_t *myTamagotchi) {
    printw("Name: %s\n", myTamagotchi->name);
    printw("   _____    \n");
    printw("  /     \\  \n");
    printw(" | o   o |  \n");
    printw(" |  ~~~  |  \n");
    printw("  \\ ._. /  \n");
    printw("  |     |   \n");
    printw("  (_) (_)   \n");
}

// prints sleepy tamagotchi avatar
void printSleepyTamagotchi(Tamagotchi_t *myTamagotchi) {
    printw("Name: %s\n", myTamagotchi->name);
    printw("   _____     \n");
    printw("  /     \\   \n");
    printw(" | -   - |   \n");
    printw(" |   .   |   \n");
    printw("  \\ ._. /   \n");
    printw(" z|     |    \n");
    printw(" (_z) (z_)   \n");
}

// prints gravestone
void printGrave(){
    printw("    .---------.      \n");
    printw("    |  R.I.P. |      \n");
    printw("    |         |      \n");
    printw("    |         |      \n");
    printw("    |         |      \n");
    printw("    |         |      \n");
    printw("    '---------'      \n");
    printw("   /           \\    \n");
    printw("__/_____________\\__ \n");
}

// prints the help dialog
void handleHelpDialog() {
    printf("Help Dialog:\n");
    printf("This is a Tamagotchi simulation game. Your goal is to keep your Tamagotchi alive and happy for as long as possible.\n");
    printf("You can interact with your Tamagotchi by feeding them, playing with them, or resting with them.\n");
    printf("Press F to feed your Tamagotchi, P to play with them, and R to rest with them.\n");
    printf("Press Q at any time to quit the program.\n");
    printf("If you neglect your Tamagotchi for too long, they may become hungry and eventually die.\n");
}
