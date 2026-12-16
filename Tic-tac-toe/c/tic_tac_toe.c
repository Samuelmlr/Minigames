#include <stdio.h>
char values[3][3] = {{' ', ' ', ' '}, {' ', ' ', ' '}, {' ', ' ', ' '}};
void show_board() {
    printf(" %c | %c | %c\n --|---|--\n %c | %c | %c\n --|---|--\n %c | %c | %c\n", values[0][0],
           values[0][1], values[0][2], values[1][0], values[1][1], values[1][2], values[2][0],
           values[2][1], values[2][2]);
}
int win_evaluation(int row, int column, int turn) {
    // check only row, column and diagonals which contains the entered position
    char symbol = 0;
    // if odd, it's circles turn
    if (turn % 2 != 0) {
        symbol = 'O';
    }
    // if even, it's crosses turn
    else {
        symbol = 'X';
    }
    // checking all of the rows and columns
    if ((values[row][0] == symbol && values[row][1] == symbol && values[row][2] == symbol) ||
        (values[0][column] == symbol && values[1][column] == symbol &&
         values[2][column] == symbol)) {
        printf("Game over! The winner is %c!\n", symbol);
        return 0;

    }
    // checking both diagonals
    else if ((values[0][0] == symbol && values[1][1] == symbol && values[2][2] == symbol) ||
             (values[2][0] == symbol && values[1][1] == symbol && values[0][2] == symbol)) {
        printf("Game over! The winner is %c!\n", symbol);
        return 0;
    }
    return 1;
}

int input_handling(int turn) {
    // ask for coordinates and enter character to that position
    int pos_x = -1;
    int pos_y = -1;
    // loop runs until correct input is entered
    while (1) {
        printf("-----Enter row and column number-----\n");
        if (scanf(" %i", &pos_x) != 1 || scanf(" %i", &pos_y) != 1) {
            printf("Wrong input, try again!\n");
            int c = 0;
            while ((c = getchar()) != '\n' && c != EOF)
                ;
            show_board();
            continue;
        }
        if (values[pos_x][pos_y] != ' ') {
            printf("Already written into, try again!\n");
            show_board();
            continue;
        }
        // checking the correctness of the entered coordinates
        if ((pos_y >= 0 && pos_y <= 2) && (pos_x >= 0 && pos_x <= 2)) {
            // if odd, it's circles turn
            if (turn % 2 != 0) {
                values[pos_x][pos_y] = 'O';
            }
            // if even, it's crosses turn
            else {
                values[pos_x][pos_y] = 'X';
            }
            break;
        } else {
            printf("Out of range, try again!\n");
            show_board();
            continue;
        }
    }
    show_board();
    return win_evaluation(pos_x, pos_y, turn);
}

int main() {
    for (int i = 1; i < 10; i++) {
        if (input_handling(i) != 1) {
            return 0;
        }
    }
    printf("Tie!\n");
    return 0;
}
