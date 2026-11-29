/*
 * Hangman - Word Guessing Game (console, C)
 * FOCP-I Mini Project
 *
 * Compile: gcc -Wall hangman.c -o hangman
 */
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

/* Predefined word list, grouped loosely by theme */
static const char *words[] = {
    "program", "variable", "pointer", "function", "array", "compiler",
    "keyboard", "monitor", "network", "algorithm", "library", "string",
    "integer", "pattern", "memory", "debug", "syntax", "loop"
};

/* Stages of the hangman drawing, indexed by number of wrong guesses */
static const char *stages[7][6] = {
    {"  +---+  ", "  |   |  ", "      |  ", "      |  ", "      |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", "      |  ", "      |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", "  |   |  ", "      |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", " /|   |  ", "      |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", " /|\\  |  ", "      |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", " /|\\  |  ", " /    |  ", "=========" },
    {"  +---+  ", "  |   |  ", "  O   |  ", " /|\\  |  ", " / \\  |  ", "=========" }
};
/* Prints the rules of the game; called from menu option 2 */
void show_instructions(void);
const char *pick_word(void);
void draw_hangman(int wrong);
void display_state(const char *display, const char *guessed, int wrong);
int  reveal_letter(const char *secret, char *display, char letter);
int  already_guessed(const char *guessed, char letter);
char read_guess(const char *guessed);
int  play_round(void);
void clear_input_line(void);

int main(void)
{
    int choice, wins = 0, losses = 0;

    srand((unsigned int)time(NULL));

    do {
        printf("\n==============================\n");
        printf("      HANGMAN - MAIN MENU\n");
        printf("==============================\n");
        printf(" 1. Play\n 2. Instructions\n 3. Scoreboard\n 4. Exit\n");
        printf("Enter choice: ");

        if (scanf("%d", &choice) != 1) {
            printf("Invalid input. Please enter a number 1-4.\n");
            clear_input_line();
            choice = 0;
            continue;
        }
        clear_input_line();

        switch (choice) {
        case 1:
            if (play_round())
                wins++;
            else
                losses++;
            break;
        case 2:
            show_instructions();
            break;
        case 3:
            printf("\nWins: %d   Losses: %d\n", wins, losses);
            break;
        case 4:
            printf("\nThanks for playing! Final score - Wins: %d, Losses: %d\n", wins, losses);
            break;
        default:
            printf("Invalid choice. Please enter a number 1-4.\n");
        }
    } while (choice != 4);

    return 0;
}

void show_instructions(void)
{
    printf("\n--- HOW TO PLAY ---\n");
    printf("The computer picks a secret word. Each letter is shown as '_'.\n");
    printf("Guess one letter at a time. Correct letters are revealed.\n");
    printf("You may make %d wrong guesses; a complete drawing\n", 6);
    printf("means you lose. Reveal the whole word to win!\n");
}

/* Pick a random word from the predefined list */
const char *pick_word(void)
{
    return words[rand() % 18];
}
/* Prints the ASCII drawing; 'wrong' (0-6) selects which stage to show from the stages array */
void draw_hangman(int wrong)
{
    int i;
    for (i = 0; i < 6; i++)
        printf("  %s\n", stages[wrong][i]);
}

void display_state(const char *display, const char *guessed, int wrong)
{
    int i;
    printf("\n");
    draw_hangman(wrong);
    printf("\nWord: ");
    for (i = 0; display[i] != '\0'; i++)
        printf("%c ", display[i]);
    printf("\nGuessed letters: %s", guessed[0] ? guessed : "(none)");
    printf("\nWrong attempts: %d / %d   Remaining: %d\n", wrong, 6, 6 - wrong);
}

/* Reveal all positions of letter in display; returns number revealed */
int reveal_letter(const char *secret, char *display, char letter)
{
    int i, count = 0;
    for (i = 0; secret[i] != '\0'; i++) {
        if (secret[i] == letter && display[i] == '_') {
            display[i] = letter;
            count++;
        }
    }
    return count;
}

int already_guessed(const char *guessed, char letter)
{
    return strchr(guessed, letter) != NULL;
}

/* Discard the rest of the current input line */
void clear_input_line(void)
{
    int c;
    while ((c = getchar()) != '\n' && c != EOF)
        ;
}

/* Read and validate one letter; loops until valid */
 /* Uses fgets so longer input is rejected; isalpha checks it is a letter, tolower makes the guess case-insensitive */
char read_guess(const char *guessed)
{
    char line[64];

    for (;;) {
        printf("Guess a letter: ");
        if (fgets(line, sizeof line, stdin) == NULL)
            exit(0);               /* end of input */
        if (strlen(line) != 2 || line[1] != '\n' || !isalpha((unsigned char)line[0])) {
            printf("Please enter exactly one letter (a-z).\n");
            continue;
        }
        line[0] = (char)tolower((unsigned char)line[0]);
        if (already_guessed(guessed, line[0])) {
            printf("You already guessed '%c'. Try another.\n", line[0]);
            continue;
        }
        return line[0];
    }
}

/* Plays one round. Returns 1 for win, 0 for loss */
int play_round(void)
{
    const char *secret = pick_word();
    size_t len = strlen(secret);
    char display[32];
    char guessed[27] = "";
    int wrong = 0, glen = 0;
    char g;

    memset(display, '_', len);
    display[len] = '\0';

    printf("\nI have picked a word with %lu letters. Good luck!\n", (unsigned long)len);

    while (wrong < 6 && strchr(display, '_') != NULL) {
        display_state(display, guessed, wrong);
        g = read_guess(guessed);
        guessed[glen++] = g;
        guessed[glen] = '\0';

        if (reveal_letter(secret, display, g) > 0) {
            printf("Good guess! '%c' is in the word.\n", g);
        } else {
            wrong++;
            printf("Sorry, '%c' is not in the word.\n", g);
        }
    }

    display_state(display, guessed, wrong);
    if (wrong < 6) {
        printf("\n*** YOU WIN! The word was \"%s\". ***\n", secret);
        return 1;
    }
    printf("\n*** GAME OVER! You lost. The word was \"%s\". ***\n", secret);
    return 0;
}
