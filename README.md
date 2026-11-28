# WordVault: The Last Letter

**FOCP-I C Programming Mini Project**

WordVault is a terminal-based Hangman game written in C. It combines the familiar word-guessing challenge with themed word categories, clues, difficulty selection, a score system, streaks, and a colorful terminal presentation.

The player tries to uncover a hidden word one letter at a time. Every incorrect guess advances the classic Hangman drawing and reduces the remaining chances. Solve the word before the drawing is complete to win the round.

---

## Project at a Glance

- **Project name:** WordVault: The Last Letter
- **Language:** C
- **Project type:** Console / terminal game
- **Compiler:** GCC or another C11-compatible compiler
- **Main source file:** `wordvault.c`

## Features

### 1. Classic Hangman
A traditional Hangman drawing is shown in the terminal. Each wrong letter adds the next part of the drawing, making the remaining chances easy to understand.

### 2. Word Categories and Clues
Words are selected randomly from several categories, including C Programming, Technology, Science, Nature, Places, Food, and Sports. Each word comes with a clue to help the player.

### 3. Optional Extra Clue
Press `?` when prompted to reveal an additional clue. The extra clue can help solve a difficult word, but using it removes the no-hint bonus for that round.

### 4. Difficulty Selection
Choose a difficulty at the beginning of a round:
- **Easy:** 8 incorrect guesses
- **Normal:** 6 incorrect guesses
- **Hard:** 5 incorrect guesses

### 5. Score and Streak
Correct letter guesses earn points. A successful round awards a bonus based on remaining chances, plus a bonus for solving without the extra clue. Consecutive wins increase the streak; a lost round resets it.

### 6. Input Validation
The game checks user input, rejects non-letter entries, and prevents a letter from being guessed more than once in the same round.

### 7. Simple, Colorful Interface
The interface uses a framed title, readable sections, colored status messages, a chance meter, and a clear menu. It is designed to be attractive without overwhelming the actual game.

### 8. Menu and Score Reset
The main menu lets the player start a round, read instructions, reset the score and streak, or exit the game.

---

## How to Compile and Run

You need a C compiler such as GCC.

### Windows (GCC / MinGW, PowerShell)

Open the project folder in VS Code and use the terminal:

```powershell
gcc -std=c11 -Wall -Wextra wordvault.c -o wordvault.exe
.\wordvault.exe
```

If your terminal does not display colors, use Windows Terminal or the integrated VS Code terminal with ANSI color support.

### Linux / macOS

```bash
gcc -std=c11 -Wall -Wextra wordvault.c -o wordvault
./wordvault
```

---

## How to Play

1. Run the program and select **Play a round**.
2. Choose Easy, Normal, or Hard difficulty.
3. Read the category and clue displayed on screen.
4. Enter one alphabet letter and press Enter.
5. If the letter is in the word, its hidden positions are revealed.
6. If it is not in the word, the Hangman drawing advances and one chance is lost.
7. Enter `?` once during the round to request the extra clue.
8. Continue until the word is completely revealed or the chances run out.
9. View your round result, score, and streak, then return to the menu for another round.

## Scoring Rules

- Each correct letter guess: **+10 points**
- Win bonus: **5 points for each remaining chance**
- No-extra-clue bonus: **+15 points**
- Win: streak increases by one
- Loss: streak resets to zero

The score is maintained for the current program session and resets when the program is closed.

## C Programming Concepts Used

This project demonstrates several core C concepts:

- **Variables and data types:** integers, characters, strings, and constants
- **Arrays:** word bank, guessed-letter tracking, and revealed-letter tracking
- **Structures:** `WordEntry` groups a word with its category and clues
- **Strings:** storing, measuring, and displaying words
- **Functions:** separate functions for menu, gameplay, drawing, clues, and display
- **Loops:** repeated menu and guessing rounds
- **Conditional statements:** checking guesses, wins, losses, and menu choices
- **Random number generation:** selecting a random word using `rand()`, `srand()`, and `time()`
- **Character handling:** `tolower()`, `toupper()`, `isalpha()`, and `isspace()`
- **Formatted input/output:** `printf()` and `fgets()`
- **Input validation:** checking menu selections and letter guesses

## Project Structure

```text
WordVault_The_Last_Letter/
├── wordvault.c
└── README.md
```

This compact submission contains the complete game source and its documentation. The game does not require external libraries or additional data files.

## Customization

You can extend the game by:
- Adding more entries to `word_bank`
- Adding new categories and clues
- Changing difficulty limits or scoring values
- Adding a timed mode or a local high-score file
- Adding more visual themes or sound effects

## Conclusion

WordVault: The Last Letter is a small but complete C programming project that applies fundamental programming concepts in an interactive game. It provides a familiar Hangman experience with added clues, difficulty, score, streaks, and a polished terminal interface.


### Terminal display compatibility

The **USED** row displays guessed letters using plain A-Z characters (or `NONE`), and **CHANCES** uses ASCII `[X]` and `[ ]` markers. These avoid Unicode symbol encoding problems in Windows terminals and GCC console runs.


## Project files

- `wordvault.c` — C source code for the game.
- `docs/Project_Report.pdf` — project report (PDF).
- `docs/Project_Report.docx` — editable project report.
- `screenshots/` — screenshots of the menu, instructions, and gameplay.

