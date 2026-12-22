// versus_level_exec_link.cpp -- Core functions as Core was built, linked in as context
//
// Core's own object file, compiled without link-time code generation, supplies the program's one
// out-of-line copy of UObject::IsA (0x4bc0) and of FStringOutputDevice's destructor (0x7c50).
// The level's commands call the first, and their unwind code the second.
#include "versus_level_exec_layout.h"

UBOOL (UObject::*Driver_IsA())(UClass *) const { return &UObject::IsA; }

void Escape(void *);
void Driver_StringOutputDevice()
{
    FStringOutputDevice Text(L"");
    Escape(&Text);
}
