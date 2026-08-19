// include section. define all inclusions.
#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define MAX_PULLS 100
#define MAX_NAME_LEN 32
#define NAME_LEN 32

// structs for game configuration, state, pull results, statistics, and history.
typedef struct
{
	int pityCounter;
	int softPityThreshold;
	int hardPityThreshold;
	double fiveStarRate;
	double fourStarRate;
} GameConfig;

typedef struct
{
	int totalPulls;
	int pityCounter;
	GameConfig config;
} GameState;

typedef struct
{
	char name[MAX_NAME_LEN];
	int rarity;
} PullResult;

typedef struct
{
	double fiveStarRate;
	double fourStarRate;
	double commonRate;
} Stats;

typedef struct
{
	char fiveStars[MAX_PULLS][MAX_NAME_LEN];
	char fourStars[MAX_PULLS][MAX_NAME_LEN];
	int fiveStarCount;
	int fourStarCount;
	int commonCount;
} GameHistory;

typedef struct
{
	GameHistory fgo;
	GameHistory hsr;
	GameHistory genshin;
} PullHistory;

// function prototypes for the main program flow and game logic.

void welcomeScreen(void);

void retrievePullHistory(void);

void init_rng(unsigned int seed);

void load_game_config(GameConfig *cfg, const char *file_or_id);

PullResult pull_once(GameState *state, GameConfig *cfg);
void pull_n(GameState *state, GameConfig *cfg, int n, PullResult results[]);

int roll_rarity(GameState *state, GameConfig *cfg);

double apply_soft_pity(GameState *state, GameConfig *cfg, double base_rate);

void save_history(GameHistory *hist, const char *filename);
void load_history(GameHistory *hist, const char *filename);
void summarize_session(GameHistory *hist);

void compute_empirical_rates(GameHistory *hist, Stats *out);

int prompt_game_choice();
int prompt_pull_amount();

char *random_choice_from_pool(char pool[][NAME_LEN], int pool_size);

void seed_from_time_or_user(unsigned int *seed);

/*
	main. directs to welcomeScreen().
*/
int main(int argc, char const *argv[])
{
	(void)argc;
	(void)argv;

	// goes to welcome screen.
	welcomeScreen();

	// if user inputs 0 in welcomeScreen, it will exit program (return 0).
	return 0;
}

void retrievePullHistory(void)
{
	// Placeholder for retrieving pull history logic.
	printf("Retrieving pull history...\n");
	// Implement the logic to retrieve and display pull history here.
}

/*
	welcome screen. welcome.
*/
void welcomeScreen(void)
{
	int gameChoice = 0;

	printf("\tC-Based Gacha Simulator\n");
	printf("****************************************\n\n");
	printf("Please select a game to simulate with:\n");
	// current games available:
	printf("1 - fate/grand order\n");
	printf("2 - Honkai: Star Rail\n");
	printf("3 - Genshin Impact\n\n");
	printf("100 - Check pull history\n\n");
	printf("****************************************\n\n");
	printf(">> ");

	scanf("%d", &gameChoice);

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
	else if (gameChoice == 2)
	{
		/* code */
	}
	else if (gameChoice == 3)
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

// Initialization & config

void init_rng(unsigned int seed)
{
	if (seed == 0)
	{
		srand(time(NULL));
	}
	else
	{
		srand(seed);
	}
};

void load_game_config(GameConfig *cfg, const char *file_or_id);

// Pull execution (centralized)
/*
	- Ask `roll_rarity()` for the rarity.
	- Fill a PullResult.
	- Update pity.
	- Increment total pulls.
	- Return the result.
*/
PullResult pull_once(GameState *state, GameConfig *cfg) 
{
		PullResult result = {"", 0};

    result.rarity = roll_rarity(state, cfg);

    if (result.rarity == 5)
    {
        snprintf(result.name, MAX_NAME_LEN, "Five-Star");
        state->pityCounter = 0;
    }
    else
    {
        snprintf(result.name, MAX_NAME_LEN, "Common Item");
        state->pityCounter++;
    }

    state->totalPulls++;

    return result;
};

void pull_n(GameState *state, GameConfig *cfg, int n, PullResult results[])
{
		if (n < 1)
    {
        return;
    }

    if (n > MAX_PULLS)
    {
        n = MAX_PULLS;
    }

    for (int i = 0; i < n; i++)
    {
        results[i] = pull_once(state, cfg);
    }
};

// Probability & pity logic (centralized, pluggable)

int roll_rarity(GameState *state, GameConfig *cfg)
{
	double roll = (double)rand() / ((double)RAND_MAX + 1.0);

	if (state->pityCounter + 1 >= cfg->hardPityThreshold)
	{
		return 5;
	}

	if (roll < cfg->fiveStarRate)
	{
		return 5;
	}

	if (roll < cfg->fiveStarRate + cfg->fourStarRate)
	{
		return 4;
	}

	return 3;
};

double apply_soft_pity(GameState *state, GameConfig *cfg, double base_rate);

// Recording & history

void record_pull(GameHistory *hist, PullResult *res) 
{
	if (res->rarity == 5 && hist->fiveStarCount < MAX_PULLS)
    {
        snprintf(
            hist->fiveStars[hist->fiveStarCount],
            MAX_NAME_LEN,
            "%s",
            res->name
        );
        hist->fiveStarCount++;
    }
    else if (res->rarity == 4 && hist->fourStarCount < MAX_PULLS)
    {
        snprintf(
            hist->fourStars[hist->fourStarCount],
            MAX_NAME_LEN,
            "%s",
            res->name
        );
        hist->fourStarCount++;
    }
    else if (res->rarity == 3)
    {
        hist->commonCount++;
    }
};

void save_history(GameHistory *hist, const char *filename);

void load_history(GameHistory *hist, const char *filename);

// Reporting & stats

void summarize_session(GameHistory *hist);

void compute_empirical_rates(GameHistory *hist, Stats *out);

// UI / input

int prompt_game_choice();

int prompt_pull_amount();

// Utilities

char *random_choice_from_pool(char pool[][NAME_LEN], int pool_size) {
	
};

void seed_from_time_or_user(unsigned int *seed)
{
	if (seed == NULL)
	{
		srand(time(NULL));
	}
	else
	{
		srand(*seed);
	}
};