#ifndef UTIL_H_INCLUDED
#define UTIL_H_INCLUDED

#include <time.h>
#include <unistd.h>
#include <stdarg.h>

#ifdef WINDOWS
#include <windows.h>
#endif // WINDOWS

///https://stackoverflow.com/a/33412960/6620171
int nsleep(long miliseconds)
{
    struct timespec req, rem;

    if(miliseconds > 999)
    {
        req.tv_sec = (int)(miliseconds / 1000);                            /* Must be Non-Negative */
        req.tv_nsec = (miliseconds - ((long)req.tv_sec * 1000)) * 1000000; /* Must be in range of 0 to 999999999 */
    }
    else
    {
        req.tv_sec = 0;                         /* Must be Non-Negative */
        req.tv_nsec = miliseconds * 1000000;    /* Must be in range of 0 to 999999999 */
    }
    return nanosleep(&req, &rem);
}

#ifdef WINDOWS
void printToCoordinates(int x, int y, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    COORD coord;
    coord.X = x;
    coord.Y = y;
    SetConsoleCursorPosition(GetStdHandle(STD_OUTPUT_HANDLE), coord);
    va_start(args, format);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
}
///https://stackoverflow.com/a/30126700/6620171
void hidecursor()
{
    HANDLE consoleHandle = GetStdHandle(STD_OUTPUT_HANDLE);
    CONSOLE_CURSOR_INFO info;
    info.dwSize = 100;
    info.bVisible = FALSE;
    SetConsoleCursorInfo(consoleHandle, &info);
}
#else
///https://stackoverflow.com/a/1670910/6620171
void printToCoordinates(int x, int y, const char *format, ...)
{
    va_list args;
    va_start(args, format);
    printf("\033[%d;%dH", x, y);
    vprintf(format, args);
    va_end(args);
    fflush(stdout);
}
///https://stackoverflow.com/a/55313602/6620171
void hidecursor()
{
    printf("\e[?25l");
}
#endif // WINDOWS

#endif // UTIL_H_INCLUDED
