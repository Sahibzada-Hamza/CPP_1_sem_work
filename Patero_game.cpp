#include <iostream>
#include <vector>
#include <cstdlib>
#include <ctime>
using namespace std;
//-------------------------------------------------
//       Common Function
//-----------------------------------------------
template <typename T>
//===================================================
//            Functions declaration
//==================================================
inline void print_any_vector(const vector<T> &vec);
inline int rand_height_gen(int height);
inline void create_background(int height, int width, vector<vector<char>> &background);
inline void print_background(int height, int width, vector<vector<char>> &background);
//======================================================

inline void create_obstacles(int height, int width, vector<vector<char>> &background)
{
    vector<int> track_up;
    int gap = 10;
    // Upper obstacles
    // creating the obs height before
    for (int i = 1; i < width - 1; i += gap) // widht
    {
        track_up.push_back(rand_height_gen(height));
    }
    print_any_vector(track_up);
    int curr = 0, y1 = track_up[curr], y2;
    for (int i = 1; i < width - 1 && curr < track_up.size(); i += gap) // widht
    {
        y1 = track_up[curr];
        y2 = (curr + 1 < track_up.size()) ? track_up[curr + 1] : y1;
        int prev_height = y1;
        for (int k = 0; k < gap && (i + k) < width - 1; k++) // k--for covering all the gaps with same height
        {
            int curr_height = y1 + (k * (y2 - y1) / gap);
            int j = 1;
            while (j <= curr_height && j < background.size() - 1) // printing simple hashtags
            {
                background[j++][i + k] = '#';
            }
            // printing boundaries of the obstacles
            int next_height = ((i + k + 1) < width - 1)
                                  ? (y1 + ((k + 1) * (y2 - y1) / gap))
                                  : curr_height;
            if (curr_height > 0 && j < background.size())
            {
                if (next_height > curr_height)
                {
                    background[j][i + k] = '_';
                }
                else if (curr_height > prev_height)
                {
                    background[j][i + k] = '\\';
                }
                else if (curr_height > next_height)
                {
                    background[j][i + k] = '/';
                }
                else
                    background[j][i + k] = '_';
                // if (prev_height < next_height)
                // {
                //     background[j][i + k] = '\\';
                // }
            }
        }
        curr++;
    }
    // lower obstacles
    vector<int> track_down;
    for (int i = 1; i < width - 1; i++) // widht
    {
        int obs_height = rand() % ((height / 2) - 3) + 1;
        track_down.push_back(obs_height);
        for (int k = i; k < i + gap && k < width - 1; k++)
        {
            for (int j = 1; j <= obs_height; j++)
            {
                background[height - j - 1][k] = '#';
            }
        }
    }
}
//----------------------------------------------------------------
// Main Function
//-------------------------------------------------------------------
int main()
{
    // creating layer
    srand(time(0));
    const int height = 15, width = 80;
    vector<vector<char>> background(height, vector<char>(width, ' '));
    // Boundaries
    create_background(height, width, background);
    // obstacles creation
    create_obstacles(height, width, background);
    print_background(height, width, background);

    return 0;
}
//========================================
// Function Definitions
//===========================================
template <typename T>
inline void print_any_vector(const vector<T> &vec)
{
    for (const T &val : vec)
    {
        cout << val << " ";
    }
    cout << endl;
}
inline void create_background(int height, int width, vector<vector<char>> &background)
{
    // right
    for (int i = 0; i < height; i++)
    {
        background[i][0] = '|';
    }
    // top
    for (int i = 0; i < width; i++)
    {
        background[0][i] = '=';
    }
    // right
    for (int i = 1; i < height - 1; i++)
    {
        background[i][width - 1] = '|';
    }
    for (int i = 0; i < width; i++)
    {
        background[height - 1][i] = '=';
    }
}
inline void print_background(int height, int width, vector<vector<char>> &background)
{
    for (int i = 0; i < height; i++)
    {
        for (int j = 0; j < width; j++)
        {
            cout << background[i][j];
        }
        cout << endl;
    }
}
inline int rand_height_gen(int height)
{
    return rand() % ((height / 2) - 3) + 1;
}