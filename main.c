#include <stdio.h>
#include "tamagotchi.h"
#include <stdbool.h>
#include <time.h>
#include <string.h>
#include <ncurses.h>

// Source used for ncurses: https://man7.org/linux/man-pages/man3/ncurses.3x.html

int main(int argc, char *argv[]) {

    // initialize Tamagotchi_t object
    Tamagotchi_t myTamagotchi;
    myTamagotchi.prevMood = IDLE;
    myTamagotchi.curMood = IDLE;

    // initialize variables used later
    char curInput;
    bool hatched = false;
    bool prevHatched = false;
    time_t timeLastFed = 0;

    // checker for '-h' flag which prints the help dialog
    if(argc == 2 && strcmp(argv[1], "-h")==0){
        handleHelpDialog();
        return 0;
    }
    
    // starts ncurses to get character-at-a-time input
    initscr();              
    cbreak();               
    noecho();  
    // makes getch() non blocking for input and enables all keys             
    nodelay(stdscr, TRUE);  
    keypad(stdscr, TRUE);   

    while(1) { // infinite loop
        // non-blocking input, can recieve at any time while things happen in the background
        int ch = getch();     
        char curInput = 0;

        // if there is no input in terminal yet set curInput to a placeholder
        if (ch != ERR) {
            curInput = (char)ch;
        }

        // quits the game if Q is input 
        if (curInput == 'Q' || curInput == 'q') {
            break;
        }


        // if hatched, always check hunger timer
        if (hatched) {
            time_t now = time(NULL); // gets current time

            // checks if it needs to transition into Hungry or Dead
            if (difftime(now, timeLastFed) > 60.0 && myTamagotchi.curMood != HUNGRY && myTamagotchi.curMood != DEAD){
                myTamagotchi.prevMood = myTamagotchi.curMood;
                myTamagotchi.curMood = HUNGRY;
            }
            else if (difftime(now, timeLastFed) > 180.0 && myTamagotchi.curMood == HUNGRY && myTamagotchi.curMood != DEAD){
                myTamagotchi.prevMood = myTamagotchi.curMood;
                myTamagotchi.curMood = DEAD;
            }
        }

        // reset screen
        erase();

        // State machine switch statement
        switch(myTamagotchi.curMood) {
            case IDLE: // handle idle state
                idleHandler(&myTamagotchi, curInput,&timeLastFed, &hatched);
                // if we just hatched for the first time, initialize last-fed time 
                if (hatched && !prevHatched) {
                    timeLastFed = time(NULL);
                    prevHatched = true;
                }
            break;

            case HAPPY: // handle happy state and print appropriate avatar
                happyHandler(&myTamagotchi, curInput, &timeLastFed);
                printTamagotchi(&myTamagotchi);
            break;

            case SLEEPY: // handle sleepy state and print appropriate avatar
                sleepyHandler(&myTamagotchi, curInput, &timeLastFed);
                printSleepyTamagotchi(&myTamagotchi);
            break;
            
            case HUNGRY: // handle hungry state and print appropriate avatar
                hungryHandler(&myTamagotchi, curInput, &timeLastFed);
                printHungryTamagotchi(&myTamagotchi);
            break;

            case DEAD: // handle dead state and print gravestone
                deadHandler(&myTamagotchi);
                printGrave();
                // state transition after keypress without being blocking
                if (curInput != 0) {
                    myTamagotchi.prevMood = DEAD;
                    myTamagotchi.curMood = IDLE;
                    hatched = false;
                    timeLastFed = time(NULL); // reset so hunger timer doesn't re-trigger
                }   
            break;
            
        }
        refresh();   
        timeout(100);            
   }
    // end program   
    endwin();
    return 0;
}

