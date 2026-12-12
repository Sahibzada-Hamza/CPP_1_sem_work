#include <iostream>
using namespace std;
const int width = 13, height = 7;
//=================================
// Functions declaration
//=================================
inline char iswin(char mat[height][width]);
inline void print_board(char mat[height][width]);
inline void defining_board(char mat[height][width]);
//=================================
//  Main Function
//=================================
int main()
{

    char board[height][width];
    // Setting-up full board
    defining_board(board);
    // Printing the board
    print_board(board);
    int count = 0, playturn = 0;
    char currplayer = 'X';
    // Taking inputs and printing again and again
    while (count < 9)
    {
        currplayer = (playturn % 2 == 0) ? 'X' : 'O';
        // Entering row col
        int row, col;
        cout << "Enter a row(0 , 1 or 2) for player \'" << currplayer << "\' : ";
        cin >> row;
        cout << "Enter a column(0 , 1 or 2) for player \'" << currplayer << "\' : ";
        cin >> col;
        row++;
        col++;
        // calculating wrt matrix
        int matrow = 2 * row - 1;
        int colrow = 4 * col - 2;
        // Checking if entry is valid!
        if ((matrow == 1 || matrow == 3 || matrow == 5) && (colrow == 2 || colrow == 6 || colrow == 10))
        {
            if (board[matrow][colrow] == ' ')
            {
                board[matrow][colrow] = currplayer;
                count++;
                playturn++;
            }
            // logic for seeing if not already placed.
            else
            {
                cout << "Place already occupied,see write someplace else." << endl;
                continue;
            }
        }
        else
        {
            cout << "Invalid input!, re-enter values" << endl;
            continue;
        }
        // Board printing
        print_board(board);
        // seeing winner
        if (iswin(board) != 'N')
        {
            cout << "================================================" << endl;
            cout << "                Game stopped!" << endl;
            cout << "\n Player \'" << iswin(board) << "\' has won the match !" << endl;
            cout << "================================================";
            return 0;
        }
    }
    cout << "Its a draw!" << endl;
    return 0;
}
//================================================
//  Function Definitions
//================================================
// Board defined
inline void defining_board(char board[height][width])
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            board[i][j] = ' ';
        }
    }
    // Making board formation --Design
    for (int k = 0; k < height; k += 2)
    {
        for (int i = 0; i < width; i++)
        {
            board[k][i] = '=';
        }
    }
    for (int k = 1; k < height; k += 2)
    {
        for (int j = 0; j < width; j += 4)
        {
            board[k][j] = '|';
        }
    }
}
// board print
inline void print_board(char mat[height][width])
{

    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            cout << mat[i][j];
        }
        cout << endl;
    }
}
// Checking winner
inline char iswin(char mat[height][width])
{

    // checking each row horizontal
    for (int i = 1; i <= 3; i++)
    {
        int row = 2 * i - 1;
        if (mat[row][2] != ' ' && mat[row][2] == mat[row][6] && mat[row][6] == mat[row][10])
            return mat[row][2];
    }
    // checking each column Vertically
    for (int i = 1; i <= 3; i++)
    {
        int col = 4 * i - 2;
        if (mat[1][col] != ' ' && mat[1][col] == mat[3][col] && mat[5][col] == mat[3][col])
            return mat[1][col];
    }
    // Checking diagonals
    // left-right diagonal
    if (mat[1][2] != ' ' && mat[1][2] == mat[3][6] && mat[3][6] == mat[5][10])
    {
        return mat[1][2];
    }
    // right-left diagonal
    if (mat[1][10] != ' ' && mat[1][10] == mat[3][6] && mat[3][6] == mat[5][2])
    {
        return mat[1][2];
    }
    // else all return this
    return 'N';
}
