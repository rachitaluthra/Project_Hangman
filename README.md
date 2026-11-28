# Project_Hangman

**FOCP-I (C Programming) Mini Project - Hangman, a console word-guessing game in C**

**Team:** Apex (CSE A)

## Team Members
| S.No | Name | Roll No. |
|------|------|----------|
| 1 | Viraj Tanwar | 26CSU024 |
| 2 | Rachita Luthra (Team Leader) | 26CSU044 |
| 3 | Atul Duhan | 26CSU038 |
| 4 | Nimeesha Kaur | 26CSU072 |
| 5 | Manan | 26CSU004 |

## Description
The computer picks a secret word from a predefined list and shows it as underscores. Guess one letter at a time; correct letters are revealed, wrong guesses add to the hangman drawing. You lose after 6 wrong guesses.

## Features
- Menu-driven: Play, Instructions, Scoreboard, Exit
- Random word from a list of 18 words
- Letters revealed at all matching positions
- ASCII hangman drawing, guessed letters, remaining chances
- Input validation (non-letters, multiple characters, repeated guesses; case-insensitive)
- Win/loss messages showing the word, plus a session scoreboard

## C Concepts
Strings and character arrays, pointers, functions, loops, switch, random numbers (`rand`, `srand`), input validation.

## Compile and Run
```
gcc -Wall hangman.c -o hangman
./hangman
```
Windows (MinGW): `gcc -Wall hangman.c -o hangman.exe`, then `hangman.exe`

## Screenshots
| Menu | Gameplay |
|------|----------|
| ![Menu](screenshots/1_menu.png) | ![Gameplay](screenshots/2_gameplay.png) |

| Win | Loss |
|-----|------|
| ![Win](screenshots/3_win.png) | ![Loss](screenshots/4_loss.png) |

## Repository Contents
- `hangman.c` - source code
- `screenshots/` - menu, gameplay, win and loss screens
- `docs/` - completed Project Documentation
