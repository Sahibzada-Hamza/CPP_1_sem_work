#include <iostream>
#include <vector>
#include <string>
#include <iomanip>
#include "helperCells.h"

using namespace std;
// class of CELL
struct Cell
{
    string rawInput = "";
    string displayedValue = "";
};
//===================================================
//                 Printers Here!
//===================================================
inline void print_screen(string arr[][50], int rows, int cols);
//===================================================
//                 Functions Declaration!
//===================================================
inline void buildAndPrintGrid(int curRow, int curCol, string entire[][50], Cell spreadsheet[51][26], int spaces[26] = {0});

//===================================================
//                  MAIN FUNCTION!
//===================================================
int main()
{
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    int curRow = 0;
    int curCol = 1;
    // heights
    const int height = 51;
    const int width = 26;
    const int SCREEN_W = 50;
    const int SCREEN_H = 30;

    Cell spreadsheet[height][width];
    string entire[SCREEN_H][SCREEN_W];
    // spaces to 3
    int spaces[width];
    for (int i = 0; i < width; ++i)
    {
        spaces[i] = 3;
    }

    int size = 0;
    while (true)
    {
        cout << flush;
        clearScreen();
        buildAndPrintGrid(curRow, curCol, entire, spreadsheet, spaces);

        int key = readKey();

        // Act on the key pressed
        if (key == KEY_UP && curRow > 0)
        {
            curRow--;
        }
        else if (key == KEY_DOWN && curRow < height - 1) // Max index is 50 (height - 1)
        {
            curRow++;
        }
        else if (key == KEY_LEFT && curCol > 0)
        {
            curCol--;
        }
        else if (key == KEY_RIGHT && curCol < width - 1)
        {
            curCol++;
        }
        else if (key == KEY_ENTER)
        {
            char colLetter = 'A' + curCol - 1;
            cout << "\n"
                 << colLetter << curRow << " > " << flush;

            string input;
            getline(cin, input);
            size = input.size();
            spaces[curCol - 1] = max(size, spaces[curCol - 1]);

            // Input preservation
            if (!input.empty())
            {
                spreadsheet[curRow][curCol].rawInput = input;
                spreadsheet[curRow][curCol].displayedValue = input;
            }
        }
        else if (key == 'q' || key == 'Q')
        {
            cout << "End of program" << endl;
            return 0;
        }
    }
}

//===================================================
//            Functions Definitions!
//===================================================
inline void buildAndPrintGrid(int curRow, int curCol, string entire[][50], Cell spreadsheet[51][26], int spaces[26])
{
    const int height = 30;
    const int width = 50;
    // getting maximum spaces
    for (int c = 1; c < 26; c++)
    {
        int m = 3;
        for (int r = 0; r < 51; r++)
            m = max(m, (int)spreadsheet[r][c].displayedValue.size());
        spaces[c - 1] = m;
    }
    // entire array to empty
    for (int i = 3; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            entire[i][j] = "   ";
        }
    }

    // Top border line
    for (int i = 0; i < width; i++)
    {
        entire[0][i] = "___";
    }
    // Header separator line
    for (int i = 0; i < width; i++)
    {
        entire[2][i] = "---";
    }

    // A B C here
    char let = 0;
    for (int j = 2, k = 1; j < width; j++, k++)
    {
        if ((k + 1) % 2 == 0)
        {
            entire[1][j] = "|";
        }
        else
        {
            entire[1][j] = " ";
            entire[1][j] += (((let++) % 26) + 'A');
            entire[1][j] += " ";
        }
    }
    // serial numbers
    entire[1][0] = "|";
    entire[1][1] = "Sr ";
    for (int i = 0; i < height - 3; i++)
    {
        string curr_num = to_string(i);
        if (curr_num.size() == 1)
        {
            entire[i + 3][1] = " " + curr_num + " ";
        }
        else
        {
            entire[i + 3][1] = curr_num + " ";
        }
    }
    // Vertical column dividers
    for (int i = 0; i < width; i++)
    {
        if (entire[1][i] == "|")
        {
            entire[0][i] = "+";
            entire[2][i] = "+";
            for (int k = 3; k < height; k++)
            {
                entire[k][i] = "|";
            }
        }
    }

    //=====================================================
    // OUTER BOUNDARY CREATED, NOW THE SAVED DATA RESTORING..
    //======================================================
    // saved cell values
    for (int r = 0; r < height - 3; r++)
    {
        int screenRow = r + 3; // Shift down by 3 so we don't overwrite borders & headers!

        for (int c = 0; c < width; c++) // Columns A to Z
        {
            int screenCol = c * 2 + 1; // X positions
            if (screenCol < width)
            {
                string val = spreadsheet[r][c].displayedValue;
                if (!val.empty())
                {
                    entire[screenRow][screenCol] = val;
                }
            }
        }
    }

    // Highlighting active cursor position
    int activeScreenCol = curCol * 2 + 1;
    int activeScreenRow = 3 + curRow;
    if (activeScreenRow < height && activeScreenCol < width)
    {
        entire[activeScreenRow][activeScreenCol] = "|_|";
    }
    // make every cell in a column exactly the same width
    for (int j = 3; j < width; j += 2)
    {
        int w = max(3, spaces[(j / 2) - 1]);
        entire[0][j] = string(w, '_');
        entire[2][j] = string(w, '-');
        for (int r = 1; r < height; r++)
        {
            if (r == 2)
                continue;
            if ((int)entire[r][j].size() < w)
                entire[r][j].append(w - entire[r][j].size(), ' ');
        }
    }
    // Print the finalized drawing
    print_screen(entire, height, width);

    // Status bar showing the selected cell
    char colLetter = 'A' + (curCol)-1;
    cout << "Selected Cell: " << colLetter << curRow
         << " | Arrows: Move | Enter: Edit | Q: Quit" << endl;
}
//=================================================
//               PRINTERS
//=================================================
inline void print_screen(string arr[][50], int rows, int cols)
{
    for (int i = 0; i < rows; ++i)
    {
        for (int j = 0; j < cols; ++j)
        {
            cout << arr[i][j];
        }
        cout << endl;
    }
}
// left printers are extra........
// template <typename T, size_t Rows, size_t Cols>
//  inline void print_int_arr(int arr[], int size);
//  template <typename T>
//  inline void print_any_vector(const vector<T> &vec);
//  template <typename T, size_t N>
//  inline void print_any_1D_arr(const T (&vec)[N]);
//  template <typename T, size_t Rows, size_t Cols>
//  inline void print_2d_arr(const T (&arr)[Rows][Cols]);
//  template <typename T>
//  inline void print_any_vector(const vector<T> &vec)
//  {
//      for (const T &val : vec)
//      {
//          cout << val << " ";
//      }
//      cout << endl;
//  }
//  inline void print_int_arr(int arr[], int size)
//  {
//      for (int i = 0; i < size; i++)
//      {
//          cout << arr[i] << " ";
//      }
//      cout << endl;
//  }
//  template <typename T, size_t N>
//  inline void print_any_1D_arr(const T (&vec)[N])
//  {
//      for (const T &val : vec)
//      {
//          cout << val << " ";
//      }
//      cout << endl;
//  }
//  template <typename T, size_t Rows, size_t Cols>
//  inline void print_2d_arr(const T (&arr)[Rows][Cols])
//  {
//      for (size_t i = 0; i < Rows; ++i)
//      {
//          for (size_t j = 0; j < Cols; ++j)
//          {
//              cout << arr[i][j];
//          }
//          cout << endl;
//      }
//  }