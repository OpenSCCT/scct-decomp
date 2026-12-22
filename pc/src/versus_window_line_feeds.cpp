// versus_window_line_feeds.cpp -- turns the two characters \n of a localized text into a new line
#include "versus_build.h"
#include "unreal_types.h"

extern TCHAR GLineFeedText[];

// LineFormat: the converted copy stays valid until the next call.
const TCHAR *LineFormat(const TCHAR *Source)
{
    TCHAR *Result = GLineFeedText;
    while (*Source) {
        TCHAR Char = *Source++;
        if (Char == '\\') {
            Char = *Source++;
            if (Char == 'n')
                Char = '\n';
            else
                Char = Source[-1];
        } else {
            Char = Source[-1];
        }
        *Result++ = Char;
    }
    *Result = 0;
    return GLineFeedText;
}

// Scaffolding for the link, not part of the unit. Every caller passes a text it just looked up.
const TCHAR *LocalizedText(INT Index);
void Driver_LineFormat(const TCHAR **Texts)
{
    Texts[0] = LineFormat(LocalizedText(0));
    Texts[1] = LineFormat(LocalizedText(1));
}
