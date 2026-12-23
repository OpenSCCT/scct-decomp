// canvas_string_array_users.cpp -- an ordinary caller of FString, linked in

#include "../core/containers.h"

typedef unsigned short TCHAR;

// UseStrings
void UseStrings(const TCHAR *Text)
{
    FString First(Text);
    First = FString::Printf(Text, 0);
}
