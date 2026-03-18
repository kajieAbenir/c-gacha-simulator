// everything.
#include <stdio.h>

// includes getch()
#include <conio.h>

// includes srand() function and NULL pointer
#include <stdlib.h>

//  includes time() [check srand() implementation]
#include <time.h>
#include <stdbool.h>

// includes sleep() and usleep()

// usleep() = 1/1M seconds 
// e.g. usleep(1000000) = 1 second sleep

// sleep() = regular seconds
// e.g. sleep(5) = 5 seconds
#include <unistd.h>

// for string manipulation (strcpy, strcat, etc.)
#include <string.h>

/*
	prototype area. required, since we're putting int main() first before the functions.
*/

// void welcomeScreen();
// bool inputVerify(int pullChoice);
// bool checkIfExit(int pullChoice);
// void resultGenerator(int pullAmt);
// void checkTotalPulls(int fiveStar, int fourStar, int totalPulls);

// global variables.
int totalFourStar = 0;
int totalFiveStar = 0;
int totalPulls = 0;

typedef struct {
    char fiveStars[MAX_PULLS][MAX_NAME_LEN];
    char fourStars[MAX_PULLS][MAX_NAME_LEN];
    int fiveStarCount;
    int fourStarCount;
    int commonCount;
} GameHistory;

typedef struct {
    GameHistory fgo;
    GameHistory hsr;
    GameHistory genshin;
} PullHistory;

// struct idea: create new alias nalang e.g. pullHistoryStruct as FGO ganon?
// cus that would theoretically create new copy of that struct maybe.

/*
	main. directs to welcomeScreen().
*/
int main(int argc, char const *argv[]) {
	// goes to welcome screen.
	welcomeScreen();
	
	// if user inputs 0 in welcomeScreen, it will exit program (return 0).
    return 0;
}

/* 
	welcome screen.
*/
void welcomeScreen() {
	int gameChoice = 0;

	printf("\tC-Based Gacha Simulator\n");
	printf("****************************************\n\n");
	printf("Please select a game to simulate with:\n");
	// current games available:
	printf("1 - fate/grand order\n");
	printf("2 - Honkai: Star Rail\n");
	printf("3 - Genshin Impact\n\n");
	printf("100 - Check pull history\n\n")
	printf("****************************************\n\n");
	printf(">> ");

	scanf("%d",&gameChoice);

	// verify what game.

	if (gameChoice == 0)
	{
		// return to int main()
		return;
	}
	else if (gameChoice == 1)
	{
		/* code */
	}
	else if (condition)
	{
		/* code */
	}
	else if (gameChoice == 100)
	{
		// goes to function where it will retrieve previous history.
		retrievePullHistory();
	}
	else
	{
		// clear screen and back to welcomeScreen();
		system("cls");
		welcomeScreen();
	}
}

// to be added. local saving history with txt file?
void retrievePullHistory(){
	for (i = 0; i < sizeof(pullHistoryStruct); i++)
	{
		/* code */
	}
	
}