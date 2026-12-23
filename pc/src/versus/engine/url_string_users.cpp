// url_string_users.cpp -- an ordinary caller of FString, linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold a function to the
// ordinary member convention when everything else is generated at link time.

#include "../core/containers.h"

typedef unsigned short TCHAR;

void UseString(const FString &Other, const TCHAR *Text)
{
    FString First(Other);
    FString Second(Text);
    First = Second;
    if (First != Other)
        First += Text;
    First = FString::Printf(Text, 0);
}
