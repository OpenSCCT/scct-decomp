// versus_number_marker.cpp -- take a section-sign "(number)" marker out of a text
#include "versus_core_misc.h"

inline void appMemmove(void *Dest, const void *Source, INT Count)
{
    memmove(Dest, Source, Count);
}

// ExtractNumberMarker_11960
__declspec(noinline) INT ExtractNumberMarker_11960(TCHAR *Text)
{
    TCHAR *Marker = wcsstr(Text, L"\xa7(");
    INT Value = 0;
    if (Marker) {
        *Marker = 0;
        Marker += 2;
        TCHAR *End = wcschr(Marker, ')');
        *End = 0;
        Value = _wtoi(Marker);
        End++;
        appMemmove(Marker - 2, End, (wcslen(End) + 1) * sizeof(TCHAR));
    }
    return Value;
}

// Scaffolding for the link, not part of the unit.
INT Driver_Extract(TCHAR *Text)
{
    return ExtractNumberMarker_11960(Text) + ExtractNumberMarker_11960(Text + 1);
}
