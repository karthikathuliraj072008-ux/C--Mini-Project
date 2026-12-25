/*
 * TIC-TAC-TOE PRO
 * Mini Project - 26GE005
 * Problem Solving Using C
 *
 * Features:
 * 1. Player vs Player
 * 2. Player vs Computer
 * 3. Easy, Medium and Hard difficulty
 * 4. Colourful game board
 *
 * Concepts:
 * Arrays, functions, loops, decision making,
 * recursion and random numbers
 */

#include <stdio.h>
#include <stdlib.h>
#include <time.h>

#define SIZE 3

/* ANSI Colour Codes */
#define RESET   "\033[0m"
#define RED     "\033[1;31m"
#define GREEN   "\033[1;32m"
#define YELLOW  "\033[1;33m"
#define BLUE    "\033[1;34m"
#define MAGENTA "\033[1;35m"
#define CYAN    "\033[1;36m"

/* Function declarations */
void initializeBoard(char board[SIZE][SIZE]);
void displayBoard(char board[SIZE][SIZE]);
int checkWinner(char board[SIZE][SIZE], char player);
int isBoardFull(char board[SIZE][SIZE]);
int readNumber(void);
void computerMove(char board[SIZE][SIZE], int difficulty);
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing);

/* Initialize board */
void initializeBoard(char board[SIZE][SIZE])
{
    int i, j;
    char number = '1';

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {
            board[i][j] = number++;
        }
    }
}

/* Display colourful board */
void displayBoard(char board[SIZE][SIZE])
{
    int i, j;

    printf("\n");

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {

            if (board[i][j] == 'X')
                printf(RED " X " RESET);
            else if (board[i][j] == 'O')
                printf(BLUE " O " RESET);
            else
                printf(CYAN " %c " RESET, board[i][j]);

            if (j < SIZE - 1)
                printf(YELLOW "|" RESET);
        }

        printf("\n");

        if (i < SIZE - 1)
            printf(YELLOW "---+---+---\n" RESET);
    }

    printf("\n");
}

/* Check winner */
int checkWinner(char board[SIZE][SIZE], char player)
{
    int i;

    /* Check rows and columns */
    for (i = 0; i < SIZE; i++) {

        if (board[i][0] == player &&
            board[i][1] == player &&
            board[i][2] == player)
            return 1;

        if (board[0][i] == player &&
            board[1][i] == player &&
            board[2][i] == player)
            return 1;
    }

    /* Check diagonals */
    if (board[0][0] == player &&
        board[1][1] == player &&
        board[2][2] == player)
        return 1;

    if (board[0][2] == player &&
        board[1][1] == player &&
        board[2][0] == player)
        return 1;

    return 0;
}

/* Check whether board is full */
int isBoardFull(char board[SIZE][SIZE])
{
    int i, j;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {

            if (board[i][j] != 'X' &&
                board[i][j] != 'O')
                return 0;
        }
    }

    return 1;
}

/*
 * Read one whole line and return the number in it.
 * Returns 0 if the line is not exactly one number.
 * Ends the program if input is closed.
 */
int readNumber(void)
{
    char line[64];
    char extra;
    int value, ch, i;

    if (fgets(line, sizeof line, stdin) == NULL) {
        printf("\nInput closed. Exiting.\n");
        exit(0);
    }

    /* Discard the rest of an over-long line */
    for (i = 0; line[i] != '\0' && line[i] != '\n'; i++) {
    }

    if (line[i] != '\n') {
        while ((ch = getchar()) != '\n' && ch != EOF) {
        }
        return 0;
    }

    if (sscanf(line, "%d %c", &value, &extra) != 1)
        return 0;

    return value;
}

/* Minimax algorithm for hard mode */
int minimax(char board[SIZE][SIZE], int depth, int isMaximizing)
{
    int i, j;
    int score;
    int bestScore;
    char original;

    /* Computer wins */
    if (checkWinner(board, 'X'))
        return 10 - depth;

    /* Human wins */
    if (checkWinner(board, 'O'))
        return depth - 10;

    /* Draw */
    if (isBoardFull(board))
        return 0;

    bestScore = isMaximizing ? -1000 : 1000;

    for (i = 0; i < SIZE; i++) {
        for (j = 0; j < SIZE; j++) {

            if (board[i][j] != 'X' &&
                board[i][j] != 'O') {

                original = board[i][j];
                board[i][j] = isMaximizing ? 'X' : 'O';

                score = minimax(board, depth + 1, !isMaximizing);

                board[i][j] = original;

                if (isMaximizing ? score > bestScore
                                 : score < bestScore)
                    bestScore = score;
            }
        }
    }

    return bestScore;
}

/* Computer move */
void computerMove(char board[SIZE][SIZE], int difficulty)
{
    int i, j;
    int row = -1, col = -1;
    int bestScore = -1000;
    int score;

    int emptyCells[SIZE * SIZE][2];
    int count = 0;
    int choice;

    char original;

    /* Medium - first try to win, then block */
    if (difficulty == 2) {

        const char marks[2] = {'X', 'O'};
        int m;

        for (m = 0; m < 2 && row == -1; m++) {
            for (i = 0; i < SIZE && row == -1; i++) {
                for (j = 0; j < SIZE && row == -1; j++) {

                    if (board[i][j] != 'X' &&
                        board[i][j] != 'O') {

                        original = board[i][j];
                        board[i][j] = marks[m];

                        if (checkWinner(board, marks[m])) {
                            row = i;
                            col = j;
                        }

                        board[i][j] = original;
                    }
                }
            }
        }
    }

    /* Hard - Minimax algorithm */
    else if (difficulty == 3) {

        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {

                if (board[i][j] != 'X' &&
                    board[i][j] != 'O') {

                    original = board[i][j];
                    board[i][j] = 'X';

                    score = minimax(board, 0, 0);

                    board[i][j] = original;

                    if (score > bestScore) {
                        bestScore = score;
                        row = i;
                        col = j;
                    }
                }
            }
        }
    }

    /* Easy, or Medium with no win/block - random move */
    if (row == -1) {

        for (i = 0; i < SIZE; i++) {
            for (j = 0; j < SIZE; j++) {

                if (board[i][j] != 'X' &&
                    board[i][j] != 'O') {

                    emptyCells[count][0] = i;
                    emptyCells[count][1] = j;
                    count++;
                }
            }
        }

        if (count > 0) {
            choice = rand() % count;
            row = emptyCells[choice][0];
            col = emptyCells[choice][1];
        }
    }

    /* Place computer's symbol */
    if (row != -1) {

        board[row][col] = 'X';

        printf(MAGENTA "\nComputer selected position %d\n" RESET,
               row * SIZE + col + 1);
    }
}

/* Main function */
int main(void)
{
    char board[SIZE][SIZE];
    char currentPlayer;

    int row, col, position;
    int mode, difficulty = 1;
    int gameOver = 0;

#ifdef _WIN32
    system("");   /* enables ANSI colours in the Windows console */
#endif

    /* Initialize random number generator */
    srand((unsigned int)time(NULL));

    initializeBoard(board);

    printf(MAGENTA
           "\n=================================\n"
           "       TIC-TAC-TOE PRO\n"
           "=================================\n"
           RESET);

    /* Select game mode */
    printf("\nSelect Game Mode:\n");
    printf("1. Player vs Player\n");
    printf("2. Player vs Computer\n");

    do {
        printf("Enter choice (1 or 2): ");
        mode = readNumber();
    } while (mode < 1 || mode > 2);

    /* Select difficulty */
    if (mode == 2) {

        printf(YELLOW "\nSelect Difficulty Level:\n" RESET);
        printf("1. Easy\n");
        printf("2. Medium\n");
        printf("3. Hard\n");

        do {
            printf("Enter difficulty (1-3): ");
            difficulty = readNumber();
        } while (difficulty < 1 || difficulty > 3);
    }

    /*
     * X always starts first.
     * In computer mode, X is the computer.
     * In player mode, X is Player 1.
     */
    currentPlayer = 'X';

    printf(CYAN "\nGame Started!\n" RESET);

    if (mode == 2)
        printf("You are O and Computer is X.\n");
    else
        printf("Player 1 is X and Player 2 is O.\n");

    printf("Enter the number of an empty cell (1 to 9).\n");

    /* Game loop */
    while (!gameOver) {

        displayBoard(board);

        /* Computer's turn */
        if (mode == 2 && currentPlayer == 'X') {

            computerMove(board, difficulty);
        }

        /* Human player's turn */
        else {

            printf(YELLOW "Player %c, enter position: " RESET,
                   currentPlayer);

            position = readNumber();

            if (position < 1 || position > SIZE * SIZE) {
                printf(RED "Invalid input! Enter 1 to 9.\n" RESET);
                continue;
            }

            row = (position - 1) / SIZE;
            col = (position - 1) % SIZE;

            /* Check occupied cell */
            if (board[row][col] == 'X' ||
                board[row][col] == 'O') {

                printf(RED "Cell already occupied! Try again.\n" RESET);
                continue;
            }

            /* Place player's symbol */
            board[row][col] = currentPlayer;
        }

        /* Check winner */
        if (checkWinner(board, currentPlayer)) {

            displayBoard(board);

            if (mode == 2 && currentPlayer == 'X')
                printf(RED "Computer wins!\n" RESET);
            else
                printf(GREEN "Congratulations! Player %c wins!\n" RESET,
                       currentPlayer);

            gameOver = 1;
        }

        /* Check draw */
        else if (isBoardFull(board)) {

            displayBoard(board);
            printf(YELLOW "The game is a draw!\n" RESET);
            gameOver = 1;
        }

        /* Switch player */
        else {
            currentPlayer = (currentPlayer == 'X') ? 'O' : 'X';
        }
    }

    printf(CYAN "\nThank you for playing!\n" RESET);

    return 0;
}