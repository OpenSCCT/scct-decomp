// error_history.cpp -- the list of the functions that an error has passed on its way out
#include "app_text.h"
#include "program_state.h"

extern INT GErrorHistCount;             // 0x112d715c: how many names the list has. The name is invented.

// AddErrorHistory (0x3cce70): adds the name of a function that an error leaves. The name is invented.
void AddErrorHistory(const TCHAR *Fmt, ...)
{
    GIsCriticalError = 1;
    TCHAR Text[4096];
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    if (GErrorHistCount++)
        appStrncat(GErrorHist, L" <- ", ARRAY_COUNT(GErrorHist));
    appStrncat(GErrorHist, Text, ARRAY_COUNT(GErrorHist));
}
