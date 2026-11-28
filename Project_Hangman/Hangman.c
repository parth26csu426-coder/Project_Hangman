/*
 * Project_Hangman - Word Guessing Game in C
 * FOCP-I (C Programming) Mini Project
 *
 * The computer picks a secret word from a predefined list.
 * The player guesses one letter at a time and must find the whole word
 * before running out of incorrect attempts.
 *
 * C concepts used: strings, character arrays, pointers, functions,
 *                  random number generation, loops, switch, conditionals.
 *
 * Compile: gcc -Wall -o hangman hangman.c
 * Run    : ./hangman        (Windows: hangman.exe)
 */

#include <stdio.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
#include <time.h>

#define MAX_WRONG    6      /* incorrect attempts allowed            */
#define MAX_WORD_LEN 20     /* longest word + room for '\0'          */
#define ALPHABETS    26
#define INPUT_SIZE   100

/* Predefined list of secret words (array of string pointers) */
const char *wordList[] = {
    "computer", "program", "pointer", "variable", "function",
    "keyboard", "compiler", "algorithm", "array", "string",
    "loop", "memory", "network", "database", "software",
    "hardware", "debugging", "integer", "character", "library"
};
const int WORD_COUNT = sizeof(wordList) / sizeof(wordList[0]);

/* ---------- Function prototypes ---------- */
void  showMenu(void);
void  showInstructions(void);
void  clearInputBuffer(void);
int   readMenuChoice(void);
const char *pickRandomWord(void);
void  initDisplay(char *display, const char *word);
int   revealLetter(const char *word, char *display, char guess);
int   alreadyGuessed(const char *guessed, char ch);
char  getValidGuess(const char *guessed);
void  drawHangman(int wrong);
void  showGameStatus(const char *display, const char *guessed, int wrong);
int   playGame(void);
void  showScoreBoard(int played, int won, int lost);

/* ---------- Main ---------- */
int main(void)
{
    int choice;
    int gamesPlayed = 0, gamesWon = 0, gamesLost = 0;

    srand((unsigned int)time(NULL));   /* seed random number generator */

    do {
        showMenu();
        choice = readMenuChoice();

        switch (choice) {
            case 1:
                if (playGame()) {
                    gamesWon++;
                } else {
                    gamesLost++;
                }
                gamesPlayed++;
                break;
            case 2:
                showInstructions();
                break;
            case 3:
                showScoreBoard(gamesPlayed, gamesWon, gamesLost);
                break;
            case 4:
                printf("\nThanks for playing Hangman. Goodbye!\n");
                break;
            default:
                printf("\nInvalid choice! Please enter a number from 1 to 4.\n");
        }
    } while (choice != 4);

    return 0;
}

/* ---------- Menu and information screens ---------- */
void showMenu(void)
{
    printf("\n=====================================\n");
    printf("        HANGMAN - WORD GAME\n");
    printf("=====================================\n");
    printf("  1. Play Game\n");
    printf("  2. Instructions\n");
    printf("  3. View Score\n");
    printf("  4. Exit\n");
    printf("-------------------------------------\n");
    printf("Enter your choice: ");
}

void showInstructions(void)
{
    printf("\n-------------- HOW TO PLAY --------------\n");
    printf("1. The computer chooses a secret word.\n");
    printf("2. The word is shown as underscores (_ _ _).\n");
    printf("3. Guess ONE letter at a time.\n");
    printf("4. Correct letter -> it appears in its place(s).\n");
    printf("5. Wrong letter   -> you lose one chance.\n");
    printf("6. You have %d wrong attempts. After that, you lose!\n", MAX_WRONG);
    printf("7. Guess all the letters to win the game.\n");
    printf("-----------------------------------------\n");
}

void showScoreBoard(int played, int won, int lost)
{
    printf("\n------------- SCORE BOARD -------------\n");
    printf("Games played : %d\n", played);
    printf("Games won    : %d\n", won);
    printf("Games lost   : %d\n", lost);
    printf("-----------------------------------------\n");
}

/* ---------- Input helpers ---------- */

/* Throw away any leftover characters in the input line */
void clearInputBuffer(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF) {
        /* discard */
    }
}

/* Read a menu choice safely; returns -1 if input is not a number */
int readMenuChoice(void)
{
    int choice;

    int result = scanf("%d", &choice);

    if (result == EOF) {
        return 4;                   /* input closed - exit the game */
    }
    if (result != 1) {
        clearInputBuffer();
        return -1;
    }
    clearInputBuffer();
    return choice;
}

/*
 * Ask the player for a letter until a valid one is entered.
 * Valid = exactly one alphabet character that was not guessed before.
 * guessed is a character array holding all letters tried so far.
 */
char getValidGuess(const char *guessed)
{
    char input[INPUT_SIZE];
    char ch;

    while (1) {
        printf("Enter a letter: ");

        if (fgets(input, sizeof(input), stdin) == NULL) {
            return '\0';                    /* input closed (EOF) */
        }

        input[strcspn(input, "\n")] = '\0'; /* remove newline */

        if (strlen(input) != 1) {
            printf("  Please enter exactly ONE letter.\n");
            continue;
        }

        ch = input[0];

        if (!isalpha((unsigned char)ch)) {
            printf("  Invalid input! Only alphabets are allowed.\n");
            continue;
        }

        ch = (char)tolower((unsigned char)ch);

        if (alreadyGuessed(guessed, ch)) {
            printf("  You already guessed '%c'. Try a different letter.\n", ch);
            continue;
        }

        return ch;
    }
}

/* ---------- Game logic ---------- */

/* Pick a random word using rand() */
const char *pickRandomWord(void)
{
    int index = rand() % WORD_COUNT;
    return wordList[index];
}

/* Fill display with '_' for every letter of the word */
void initDisplay(char *display, const char *word)
{
    int i;
    int len = (int)strlen(word);

    for (i = 0; i < len; i++) {
        *(display + i) = '_';       /* pointer notation */
    }
    *(display + len) = '\0';
}

/*
 * Reveal all positions in word that match guess.
 * Returns how many positions were revealed (0 = wrong guess).
 */
int revealLetter(const char *word, char *display, char guess)
{
    int count = 0;
    const char *w = word;
    char *d = display;

    while (*w != '\0') {
        if (*w == guess) {
            *d = guess;
            count++;
        }
        w++;
        d++;
    }
    return count;
}

/* Check whether ch is already present in the guessed string */
int alreadyGuessed(const char *guessed, char ch)
{
    const char *p;

    for (p = guessed; *p != '\0'; p++) {
        if (*p == ch) {
            return 1;
        }
    }
    return 0;
}

/* Draw the hangman figure for the given number of wrong guesses */
void drawHangman(int wrong)
{
    printf("\n   +-----+\n");
    printf("   |     |\n");

    printf("   |     %c\n", (wrong >= 1) ? 'O' : ' ');

    printf("   |    %c%c%c\n",
           (wrong >= 3) ? '/' : ' ',
           (wrong >= 2) ? '|' : ' ',
           (wrong >= 4) ? '\\' : ' ');

    printf("   |    %c %c\n",
           (wrong >= 5) ? '/' : ' ',
           (wrong >= 6) ? '\\' : ' ');

    printf("   |\n");
    printf(" =====\n");
}

/* Show the figure, the word so far, guessed letters and chances left */
void showGameStatus(const char *display, const char *guessed, int wrong)
{
    const char *p;

    drawHangman(wrong);

    printf("\nWord    : ");
    for (p = display; *p != '\0'; p++) {
        printf("%c ", *p);
    }

    printf("\nGuessed : ");
    if (*guessed == '\0') {
        printf("(none)");
    }
    for (p = guessed; *p != '\0'; p++) {
        printf("%c ", *p);
    }

    printf("\nChances left: %d\n\n", MAX_WRONG - wrong);
}

/* Play one full round. Returns 1 if the player wins, 0 if loses. */
int playGame(void)
{
    const char *secret = pickRandomWord();
    char display[MAX_WORD_LEN];
    char guessed[ALPHABETS + 1] = "";
    int wrong = 0;
    int guessCount = 0;
    int lettersLeft;
    int found;
    char guess;

    initDisplay(display, secret);
    lettersLeft = (int)strlen(secret);

    printf("\n*** New game started! The word has %d letters. ***\n",
           (int)strlen(secret));

    while (wrong < MAX_WRONG && lettersLeft > 0) {
        showGameStatus(display, guessed, wrong);

        guess = getValidGuess(guessed);
        if (guess == '\0') {                /* EOF - stop the game */
            printf("\nInput ended. Game aborted.\n");
            return 0;
        }

        guessed[guessCount++] = guess;
        guessed[guessCount] = '\0';

        found = revealLetter(secret, display, guess);

        if (found > 0) {
            lettersLeft -= found;
            printf("\nGood job! '%c' is in the word (%d time%s).\n",
                   guess, found, (found > 1) ? "s" : "");
        } else {
            wrong++;
            printf("\nSorry, '%c' is NOT in the word.\n", guess);
        }
    }

    showGameStatus(display, guessed, wrong);

    if (lettersLeft == 0) {
        printf("*** CONGRATULATIONS! You won! ***\n");
        printf("The word was: %s\n", secret);
        return 1;
    }

    printf("*** GAME OVER! You lost. ***\n");
    printf("The correct word was: %s\n", secret);
    return 0;
}
