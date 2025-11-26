/**
 * Creator: Lieutenant Tesla
 * Creation date: 08/01/2023
 * Project name: Double Pendulum Simulator
 * Descrition: A GUI program which simulate a double pendulum motion (changable by a settings menu)
 */

#define WINDOWS
#define DEBUG false

#ifdef WINDOWS
    #include <windows.h>
#endif

#ifdef LINUX
    #include <unistd.h>
#endif

#include <iostream>
#include "../header/main.hpp"
#include "../header/graphics.hpp"

using namespace std;

int main(int argc, char *argv[])
{
    if (!DEBUG)
    {
        hideConsole();
    }
    draw();

    return 0;
}


#ifdef WINDOWS
void Gotoxy(short x, short y)
{
    COORD dwPos = {x, y};

    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), dwPos);
}

void hideConsole()
{
    HWND hWnd = GetConsoleWindow();
    ShowWindow(hWnd, SW_HIDE);
}
#endif

#ifdef LINUX
void ShowConsoleCursor(bool showFlag)
{
}

void Gotoxy(short x, short y)
{
}
#endif
