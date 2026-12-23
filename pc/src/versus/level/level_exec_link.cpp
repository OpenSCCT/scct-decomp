// level_exec_link.cpp -- Core functions as Core was built, linked in as context
//
// The level's commands call the first, and their unwind code the second.
#include "level_exec_layout.h"

UBOOL (UObject::*Driver_IsA())(UClass *) const { return &UObject::IsA; }

void Escape(void *);
void Driver_StringOutputDevice()
{
    FStringOutputDevice Text(L"");
    Escape(&Text);
}
