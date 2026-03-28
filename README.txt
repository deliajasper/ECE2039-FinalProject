--------------------------------------------------------------------------------
OVERVIEW
--------------------------------------------------------------------------------
This is a FSM that simulates the classic Tamagotchi keychains. This is a virtual pet simulation written in C, running in the terminal and using the ncurses library for non-blocking i/o. The player is responsible for the wellbeing of a small ASCII creature. The creature's mood changes over time based on neglect, and in response to player keyboard inputs. The goal is to keep your Tamagotchi alive and happy for as long as possible.

The simulation has three core states: Happy, Sleepy, and Hungry. If the player does not feed their Tamagotchi for long enough, it will grow hungry, and eventually die. After death, the player may hatch a new Tamagotchi and start again without restarting the program.

--------------------------------------------------------------------------------
BUILDING THE PROGRAM
--------------------------------------------------------------------------------
In order to build this program, navigate to the folder containing all files (Makefile, tamagotchi.c, tamagotchi.h, and main.c). Run the command "make" in order to build an executable named "tamagotchi" in the current directory.

If the command "make clean" is run, this will remove all code files other than Makefile, tamagotchi.c, tamagotchi.h, and main.c to "clean up" the folder. All .o, .i, .s, and executable files will be removed.

Additionally, you must have the ncurses library installed. For Ubuntu based systems, the command is below:
  sudo apt install libncurses5-dev libncursesw5-dev
  
To be sure you are downloading the correct library for your distro, consult internet documentation.

--------------------------------------------------------------------------------
COMMAND LINE OPTIONS
--------------------------------------------------------------------------------
  ./tamagotchi
      Launches the game normally.

  ./tamagotchi -h
      Prints a help message to the terminal describing the game and controls, then exits. This does not launch the game.

--------------------------------------------------------------------------------
RUNNING THE PROGRAM
--------------------------------------------------------------------------------
  Start the game:

    ./tamagotchi

  The terminal will clear and display the welcome screen.

--------------------------------------------------------------------------------
VALID USER INPUTS
--------------------------------------------------------------------------------
  The following keys can be pressed and are valid inputs during gameplay:

  H   Hatches a new Tamagotchi (on the idle/start screen or after death). You will then be prompted to enter a name for your new pet.

  F   Feeds your Tamagotchi. Resets the hunger timer. Works in the Happy, Sleepy, and Hungry states.

  P   Play with your Tamagotchi. Transitions the pet from Happy to Sleepy.

  R   Rest with your Tamagotchi. Transitions the pet from Sleepy to Happy.

  Q   Quit the game and return to the terminal after your Tamagotchi has died (game ending).


--------------------------------------------------------------------------------
STATE MACHINE & STATE DESCRIPTION
--------------------------------------------------------------------------------
  Your Tamagotchi is always in one of five mood states. The current mood is displayed with a text message and corresponding ASCII avatar.

  IDLE
    This is the initial or starting state. The pet has not yet been hatched, or the previous pet has died. No hunger timer is running. Press H to hatch a new Tamagotchi.

  HAPPY
    The pet is happy, it's needs are met. This is the default state after hatching or feeding. The hunger timer is running. If the pet is not fed within 60 seconds, it will transition to HUNGRY.

  SLEEPY
    The pet is tired after playing. Press R to rest and return to HAPPY. The hunger timer continues to run in this state, and the pet will transition to HUNGRY after 60 seconds of not being fed.

  HUNGRY
    The pet has not been fed for 60 seconds. Press F to feed it and return to HAPPY. If the pet is not fed within 180 seconds (3 minutes) of the last feeding, it will die.

  DEAD
    The pet was not fed in time and has passed away. A gravestone is displayed. Press any key to proceed to the idle screen, then press H to hatch a new Tamagotchi or Q to exit the program.

--------------------------------------------------------------------------------
OUTPUT
--------------------------------------------------------------------------------
  All output is shown in the terminal via functions from the ncurses library. The screen constantly refreshes (about ever 100 us) to display:

    - The current mood state and a prompt describing available actions
    - The Tamagotchi's name
    - An ASCII avatar matching the current mood
    - Status messages confirming the result of player inputs

  On death, the screen displays a gravestone and a rest-in-peace message. On the idle screen after death, a condolence message is shown before allowing the player to hatch a new pet or quit the game.


--------------------------------------------------------------------------------
PROJECT FILES
--------------------------------------------------------------------------------
  main.c          Main game loop
  tamagotchi.c    State handlers, avatar printing, and other helper functions
  tamagotchi.h    Struct and enum definitions, function declarations
  Makefile        File used to make the executable which runs the program
  README.txt      User manual



END OF README
