// versus_parse_guid.cpp -- parse a GUID given as 32 hexadecimal digits
#include "versus_core_misc.h"

struct FGuid {
    DWORD A, B, C, D;
};

// Parse
__declspec(noinline) UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Guid)
{
    TCHAR Text[256];
    if (!Parse(Stream, Match, Text, 256))
        return 0;
    Guid.A = Guid.B = Guid.C = Guid.D = 0;
    if (wcslen(Text) == 32) {
        TCHAR *End;
        Guid.D = wcstoul(Text + 24, &End, 16);
        Text[24] = 0;
        Guid.C = wcstoul(Text + 16, &End, 16);
        Text[16] = 0;
        Guid.B = wcstoul(Text + 8, &End, 16);
        Text[8] = 0;
        Guid.A = wcstoul(Text, &End, 16);
    }
    return 1;
}

// Scaffolding for the link, not part of the unit.
UBOOL Driver_ParseGuid(const TCHAR *Stream, FGuid &Guid)
{
    return Parse(Stream, L"GUID=", Guid) && Parse(Stream + 1, L"PACKAGE=", Guid);
}
