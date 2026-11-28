/*
 * WordVault: The Last Letter
 * FOCP-I C Programming Mini Project
 *
 * A terminal Hangman game with categories, clues, difficulty,
 * score, streaks, and a classic progressive Hangman drawing.
 */

#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <ctype.h>
#include <time.h>

#ifdef _WIN32
#include <windows.h>
#ifndef ENABLE_VIRTUAL_TERMINAL_PROCESSING
#define ENABLE_VIRTUAL_TERMINAL_PROCESSING 0x0004
#endif
#endif

#define MAX_WORD_LEN 32
#define MAX_GUESSES 6
#define WORD_COUNT (sizeof(word_bank) / sizeof(word_bank[0]))

typedef struct {
    const char *word;
    const char *category;
    const char *clue;
    const char *extra_clue;
} WordEntry;

static const WordEntry word_bank[] = {
    {"compiler", "C PROGRAMMING", "Turns source code into another form of code.", "GCC is one example."},
    {"pointer", "C PROGRAMMING", "Stores the address of another variable.", "It uses the * and & operators."},
    {"array", "C PROGRAMMING", "A collection of same-type elements.", "Its elements are accessed using an index."},
    {"function", "C PROGRAMMING", "A reusable block of code.", "It can accept parameters and return a value."},
    {"keyboard", "TECHNOLOGY", "An input device used to type.", "It has keys such as Enter and Escape."},
    {"browser", "TECHNOLOGY", "Used to visit websites.", "Chrome and Firefox are examples."},
    {"database", "TECHNOLOGY", "Organizes information for storage and retrieval.", "SQL is often used to work with it."},
    {"algorithm", "TECHNOLOGY", "A step-by-step method for solving a problem.", "It can be represented using a flowchart."},
    {"satellite", "SCIENCE", "An object that travels around a planet.", "Some help with communication and navigation."},
    {"gravity", "SCIENCE", "A force that attracts objects with mass.", "It keeps us on the ground."},
    {"volcano", "SCIENCE", "An opening in Earth's crust that may erupt.", "It can release lava and ash."},
    {"oxygen", "SCIENCE", "A gas needed by most humans for respiration.", "Its chemical symbol is O."},
    {"library", "PLACES", "A place where books and resources are kept.", "Students often study here."},
    {"stadium", "PLACES", "A large venue for sports or events.", "It usually has seating around a field."},
    {"mountain", "NATURE", "A high natural landform.", "Everest is a famous example."},
    {"rainbow", "NATURE", "A colorful arc seen in the sky.", "It can appear when sunlight meets water droplets."},
    {"chocolate", "FOOD", "A sweet food made from cocoa.", "It may be dark, milk, or white."},
    {"sandwich", "FOOD", "Food placed between slices of bread.", "It can be filled with vegetables or cheese."},
    {"football", "SPORTS", "A team game played with a ball and goals.", "The World Cup is a major competition."},
    {"badminton", "SPORTS", "A racket sport played with a shuttlecock.", "It can be played singles or doubles."}
};

static void enable_terminal_colors(void) {
#ifdef _WIN32
    HANDLE output = GetStdHandle(STD_OUTPUT_HANDLE);
    DWORD mode = 0;
    if (output != INVALID_HANDLE_VALUE && GetConsoleMode(output, &mode)) {
        SetConsoleMode(output, mode | ENABLE_VIRTUAL_TERMINAL_PROCESSING);
    }
#endif
}

static void clear_screen(void) {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

static void pause_enter(void) {
    int ch;
    printf("\n  Press Enter to continue...");
    while ((ch = getchar()) != '\n' && ch != EOF) { }
}

static void print_banner(void) {
    printf("\n");
    printf("  \033[1;36m+------------------------------------------------+\033[0m\n");
    printf("  \033[1;36m|\033[0m                 \033[1;35mW O R D V A U L T\033[0m              \033[1;36m|\033[0m\n");
    printf("  \033[1;36m|\033[0m                \033[1;37mTHE LAST LETTER\033[0m                 \033[1;36m|\033[0m\n");
    printf("  \033[1;36m+------------------------------------------------+\033[0m\n");
    printf("  \033[2;37m       Find the word before chances run out.\033[0m\n\n");
}

static void print_hangman(int misses) {
    const char *art[7][7] = {
        {"  +---+", "  |   |", "      |", "      |", "      |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", "      |", "      |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", "  |   |", "      |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", " /|   |", "      |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", " /|\\  |", "      |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", " /|\\  |", " /    |", "      |", "========="},
        {"  +---+", "  |   |", "  O   |", " /|\\  |", " / \\  |", "      |", "========="}
    };
    int row;
    int stage = misses;
    if (stage < 0) stage = 0;
    if (stage > MAX_GUESSES) stage = MAX_GUESSES;

    printf("  \033[1;33mHANGMAN\033[0m\n");
    for (row = 0; row < 7; ++row) {
        printf("  \033[1;36m%s\033[0m\n", art[stage][row]);
    }
}

static void print_chances(int misses, int limit) {
    int i;
    int remaining = limit - misses;
    printf("  \033[1;37mCHANCES  \033[0m");
    for (i = 0; i < limit; ++i) {
        if (i < remaining)
            printf("\033[1;32m[X]\033[0m ");
        else
            printf("\033[1;31m[ ]\033[0m ");
    }
    printf(" \033[2;37m%d remaining\033[0m\n", remaining);
}

static void print_word(const char *word, const int *revealed) {
    size_t i;
    printf("  \033[1;35mWORD  \033[0m");
    for (i = 0; word[i] != '\0'; ++i) {
        if (revealed[i])
            printf(" \033[1;32m%c\033[0m ", (char)toupper((unsigned char)word[i]));
        else
            printf(" \033[1;37m_ \033[0m ");
    }
    printf("\n");
}

static void print_guessed(const int *guessed) {
    int i, any = 0;
    printf("  \033[1;37mUSED  \033[0m");
    for (i = 0; i < 26; ++i) {
        if (guessed[i]) {
            printf(" %c", 'A' + i);
            any = 1;
        }
    }
    if (!any) printf(" NONE");
    printf("\n");
}

static int is_word_complete(const char *word, const int *revealed) {
    size_t i;
    for (i = 0; word[i] != '\0'; ++i)
        if (!revealed[i]) return 0;
    return 1;
}

static int read_letter(char *letter) {
    char input[128];
    size_t i;
    printf("\n  Enter a letter (or ? for an extra clue): ");
    if (!fgets(input, sizeof(input), stdin)) return 0;

    for (i = 0; input[i] != '\0'; ++i) {
        if (!isspace((unsigned char)input[i])) {
            *letter = (char)tolower((unsigned char)input[i]);
            return 1;
        }
    }
    *letter = '\0';
    return 1;
}

static int choose_difficulty(void) {
    char input[32];
    printf("  Choose difficulty:\n");
    printf("  \033[1;32m1.\033[0m Easy   (8 chances)\n");
    printf("  \033[1;33m2.\033[0m Normal (6 chances)\n");
    printf("  \033[1;31m3.\033[0m Hard   (5 chances)\n");
    printf("  Select [1-3]: ");
    if (!fgets(input, sizeof(input), stdin)) return MAX_GUESSES;
    if (input[0] == '1') return 8;
    if (input[0] == '3') return 5;
    return MAX_GUESSES;
}

static void draw_hangman_custom(int misses, int limit) {
    /* The classic drawing has six stages; scale the miss count to those stages. */
    int scaled = (misses * MAX_GUESSES) / limit;
    print_hangman(scaled);
}

static void play_round(int *total_score, int *streak) {
    const WordEntry *entry = &word_bank[(size_t)rand() % WORD_COUNT];
    int revealed[MAX_WORD_LEN] = {0};
    int guessed[26] = {0};
    int misses = 0, limit, hint_used = 0, won;
    char letter;
    size_t i, len = strlen(entry->word);

    limit = choose_difficulty();
    if (limit > MAX_GUESSES) {
        /* Easy mode permits extra misses; the drawing remains at its final stage. */
    }

    while (misses < limit && !is_word_complete(entry->word, revealed)) {
        clear_screen();
        print_banner();
        printf("  \033[1;33mCATEGORY: %s\033[0m\n", entry->category);
        printf("  \033[2;37mClue: %s\033[0m\n", entry->clue);
        printf("  \033[2;37mType ? once for an extra clue.\033[0m\n\n");
        draw_hangman_custom(misses, limit);
        printf("\n");
        print_word(entry->word, revealed);
        print_guessed(guessed);
        print_chances(misses, limit);
        printf("  \033[1;36mSCORE: %d   STREAK: %d\033[0m\n", *total_score, *streak);

        if (!read_letter(&letter)) return;
        if (letter == '?') {
            if (!hint_used) {
                printf("\n  \033[1;34mEXTRA CLUE:\033[0m %s\n", entry->extra_clue);
                hint_used = 1;
            } else {
                printf("\n  Extra clue already used this round.\n");
            }
            pause_enter();
            continue;
        }
        if (letter < 'a' || letter > 'z') {
            printf("\n  Please enter one alphabet letter.\n");
            pause_enter();
            continue;
        }
        if (guessed[letter - 'a']) {
            printf("\n  You already tried '%c'. Pick another letter.\n", (char)toupper((unsigned char)letter));
            pause_enter();
            continue;
        }

        guessed[letter - 'a'] = 1;
        {
            int found = 0;
            for (i = 0; i < len; ++i) {
                if (entry->word[i] == letter) {
                    revealed[i] = 1;
                    found = 1;
                }
            }
            if (found) {
                printf("\n  \033[1;32mNice! '%c' is in the word.\033[0m\n", (char)toupper((unsigned char)letter));
                *total_score += 10;
            } else {
                ++misses;
                *streak = 0;
                printf("\n  \033[1;31mNo '%c' this time.\033[0m\n", (char)toupper((unsigned char)letter));
            }
        }
        pause_enter();
    }

    won = is_word_complete(entry->word, revealed);
    clear_screen();
    print_banner();
    draw_hangman_custom(misses, limit);
    printf("\n");
    print_word(entry->word, revealed);
    if (won) {
        int bonus = (limit - misses) * 5 + (hint_used ? 0 : 15);
        *total_score += bonus;
        ++(*streak);
        printf("\n  \033[1;32m+----------------------------------------+\033[0m\n");
        printf("  \033[1;32m|           WORD UNLOCKED!               |\033[0m\n");
        printf("  \033[1;32m+----------------------------------------+\033[0m\n");
        printf("  Word: \033[1;37m%s\033[0m\n", entry->word);
        printf("  Round bonus: +%d points\n", bonus);
    } else {
        printf("\n  \033[1;31m+----------------------------------------+\033[0m\n");
        printf("  \033[1;31m|            GAME OVER                   |\033[0m\n");
        printf("  \033[1;31m+----------------------------------------+\033[0m\n");
        printf("  The word was: \033[1;37m%s\033[0m\n", entry->word);
        *streak = 0;
    }
    printf("\n  Total score: %d   Current streak: %d\n", *total_score, *streak);
    pause_enter();
}

static void show_instructions(void) {
    clear_screen();
    print_banner();
    printf("  \033[1;33mHOW TO PLAY\033[0m\n");
    printf("  ------------------------------------------------\n");
    printf("  1. Choose a difficulty before each round.\n");
    printf("  2. Use the category and clue to guess the word.\n");
    printf("  3. Enter one letter at a time.\n");
    printf("  4. Correct letters are revealed in the word.\n");
    printf("  5. Every incorrect letter adds a body part.\n");
    printf("  6. Enter ? once per round for an extra clue.\n");
    printf("  7. Guess the word before your chances run out.\n");
    printf("\n  \033[1;32mScoring\033[0m\n");
    printf("  +10 points for each correct letter guess.\n");
    printf("  Win bonus depends on remaining chances.\n");
    printf("  A no-hint bonus rewards solving without help.\n");
    printf("  A win increases your streak; a miss resets it.\n");
    pause_enter();
}

int main(void) {
    char input[32];
    int score = 0, streak = 0;
    enable_terminal_colors();
    srand((unsigned int)time(NULL));

    for (;;) {
        clear_screen();
        print_banner();
        printf("  \033[1;33mMAIN MENU\033[0m\n");
        printf("  ------------------------------------------------\n");
        printf("  \033[1;32m1.\033[0m Play a round\n");
        printf("  \033[1;33m2.\033[0m How to play\n");
        printf("  \033[1;36m3.\033[0m Reset score and streak\n");
        printf("  \033[1;31m4.\033[0m Exit\n");
        printf("  ------------------------------------------------\n");
        printf("  \033[1;36mScore: %d   Streak: %d\033[0m\n", score, streak);
        printf("  Choose [1-4]: ");
        if (!fgets(input, sizeof(input), stdin)) break;

        switch (input[0]) {
            case '1':
                play_round(&score, &streak);
                break;
            case '2':
                show_instructions();
                break;
            case '3':
                score = 0;
                streak = 0;
                printf("\n  Score and streak reset.\n");
                pause_enter();
                break;
            case '4':
                clear_screen();
                print_banner();
                printf("  Thanks for playing WordVault!\n");
                printf("  Final score: %d\n\n", score);
                return 0;
            default:
                printf("\n  Invalid choice. Please select 1-4.\n");
                pause_enter();
        }
    }
    return 0;
}
