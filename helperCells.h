#ifndef HELPER_CELLS_H
#define HELPER_CELLS_H

#include <iostream>
#include <conio.h>
#include <cstdlib>

// Define the key constants specified in the assignment
const int KEY_UP = 1000;
const int KEY_DOWN = 1001;
const int KEY_LEFT = 1002;
const int KEY_RIGHT = 1003;
const int KEY_ENTER = 13; // Carriage Return / Enter
const int KEY_DELETE = 8; // Backspace / Delete key code

inline void clearScreen()
{
    // Clears the screen and moves cursor to top-left (Windows)
    system("cls");
}

inline int readKey()
{
    while (true)
    {
        int ch = _getch();

        // Handle arrow keys and special keys in Windows (which send a prefix 0 or 224)
        if (ch == 0 || ch == 224)
        {
            int ext = _getch();
            if (ext == 72)
                return KEY_UP;
            if (ext == 80)
                return KEY_DOWN;
            if (ext == 75)
                return KEY_LEFT;
            if (ext == 77)
                return KEY_RIGHT;
            // Skip other special keys like F-keys, Ins, Home, etc. as instructed
            continue;
        }

        // Handle Enter
        if (ch == 13 || ch == 10)
        {
            return KEY_ENTER;
        }

        // Handle Backspace / Delete (ASCII 8 or 127)
        if (ch == 8 || ch == 127)
        {
            return KEY_DELETE;
        }

        // Printable characters (codes 32 to 126, plus q/Q check in main)
        if (ch >= 32 && ch <= 126)
        {
            return ch;
        }

        // Skip other unlisted keys (like Esc, Tab, etc.) and keep waiting
    }
}

#endif