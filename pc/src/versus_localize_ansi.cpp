// versus_localize_ansi.cpp -- Localize for narrow texts
#include "versus_core_misc.h"

TCHAR *appFromAnsi(const ANSICHAR *Text, TCHAR *Dest);
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt, UBOOL bOptional);

// Localize
__declspec(noinline) const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key,
    const TCHAR *Package, const TCHAR *LangExt, UBOOL bOptional)
{
    return Localize(appFromAnsi(Section, 0), appFromAnsi(Key, 0), Package, LangExt, bOptional);
}

// Scaffolding for the link, not part of the unit.
const TCHAR *Driver_LocalizeAnsi(const ANSICHAR *A, const ANSICHAR *B, const TCHAR *C,
    const TCHAR *D, UBOOL E)
{
    return Localize(A, B, C, D, E) == Localize(A + 1, B, C, 0, 0) ? C : D;
}
