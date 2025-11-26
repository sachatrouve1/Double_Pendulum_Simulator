/**
 * Creator: Lieutenant Tesla
 * Creation date: 08/01/2023
 * Project name: Double Pendulum Simulator
 * Descrition: A GUI program which simulate a double pendulum motion (changable by a settings menu)
 */


#define DEBUG false



#ifdef LINUX
    #include <unistd.h>
#endif

#include <iostream>
#include "../header/main.hpp"
#include "../header/graphics.hpp"

using namespace std;

int main(int argc, char *argv[])
{

    draw();

    return 0;
}




#ifdef LINUX
void ShowConsoleCursor(bool showFlag)
{
}

void Gotoxy(short x, short y)
{
}
#endif
