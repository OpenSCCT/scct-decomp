// name_users.cpp -- an ordinary caller of small members of FName, FString and UObject,
// linked in as context
//
// Compiled without /GL. Retail has such callers too, and one is enough to hold the two constructors
// and operator== to the ordinary member convention when everything else is generated at link time.
#include "../core/name.h"
#include "../core/containers.h"
#include "object.h"

void Escape(void *);

#pragma optimize("", off)
// The addresses of new names go where the link cannot follow them.
void EscapeNames(EName Name, UBOOL &Result)
{
    FName Empty;
    FName Known(Name);
    Result = Known == Empty;
    Escape(&Empty);
    Escape(&Known);
}

void EscapeText()
{
    FString Empty;
    Escape(&Empty);
}

// UObject::GetFName too: retail calls it with the place for the result on the stack (0xe4cfa).
void EscapeObjectName(UObject *Object)
{
    FName Known = Object->GetFName();
    Escape(&Known);
}
#pragma optimize("", on)
