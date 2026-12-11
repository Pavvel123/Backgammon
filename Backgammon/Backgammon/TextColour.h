#pragma once
#include <Windows.h>

void TextColour(int colour)
{
    SetConsoleTextAttribute(GetStdHandle(STD_OUTPUT_HANDLE), colour);
}