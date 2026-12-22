// versus_url_encode.cpp -- text as a web address carries it
#include "versus_property_core.h"

// UrlEncode: every character that is no letter or digit becomes %xx. The name is ours.
FString UrlEncode(const TCHAR *Text)
{
    FString Result;
    for (INT i = 0; Text[i]; i++) {
        if ((Text[i] >= 'a' && Text[i] <= 'z') || (Text[i] >= 'A' && Text[i] <= 'Z')
            || (Text[i] >= '0' && Text[i] <= '9'))
            Result = Result + FString::Printf(L"%c", Text[i]);
        else
            Result = Result + FString::Printf(L"%%%02x", Text[i]);
    }
    return Result;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_UrlEncode(FString *Results, const TCHAR **Texts)
{
    Escape(&GMalloc);
    Results[0] = UrlEncode(Texts[0]);
    Results[1] = UrlEncode(Texts[1]);
}
