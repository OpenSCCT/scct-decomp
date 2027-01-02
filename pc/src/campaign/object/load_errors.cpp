// load_errors.cpp -- what happens when an object or a class is not found
#include "../core/app_strings.h"
#include "../core/containers.h"
#include "../core/feedback_context.h"
#include "linker.h"

// SafeLoadError (0x3d6c10): throws the error when the load flags ask for it. The longer text goes to the log as a
// warning unless the flags ask for silence. The name is that of Versus.
void __cdecl SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Fmt, ...)
{
    TCHAR Text[4096];
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    if (LoadFlags & LOAD_Throw)
        appThrowf(L"%s", Error);
    if (!(LoadFlags & LOAD_NoWarn))
        GWarn->Logf(L"%s", Text);
}
