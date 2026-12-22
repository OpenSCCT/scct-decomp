// versus_actor_end_touch.cpp -- AActor::EndTouch
#include "versus_actor_touching.h"

struct AActor_eventUnTouch_Parms {
    AActor *Other;
};

// The script event UnTouch.
__declspec(noinline) void AActor::eventUnTouch(AActor *Other)
{
    if (IsProbing(NAME_UnTouch)) {
        AActor_eventUnTouch_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_UnTouch), &Parms);
    }
}

// FAKEMATCH: the same event; the original calls one function in both places, and the compiler
// expands only the second call
__forceinline void AActor::eventUnTouchInline(AActor *Other)
{
    if (IsProbing(NAME_UnTouch)) {
        AActor_eventUnTouch_Parms Parms;
        Parms.Other = Other;
        ProcessEvent(FindFunctionChecked(NAME_UnTouch), &Parms);
    }
}

// AActor::EndTouch
void AActor::EndTouch(AActor *Other, UBOOL bNoNotifySelf)
{
    if (!bNoNotifySelf && Touched(this).ContainsItem(Other))
        eventUnTouch(Other);
    Touched(this).RemoveItem(Other);
    if (Touched(Other).ContainsItem(this)) {
        Other->eventUnTouchInline(this);
        Touched(Other).RemoveItem(this);
    }
}

// Scaffolding for the link, not part of the unit.
void Driver_EndTouch(AActor *A, AActor *B, AActor *C)
{
    A->EndTouch(B, 0);
    A->EndTouch(C, 1);
}
