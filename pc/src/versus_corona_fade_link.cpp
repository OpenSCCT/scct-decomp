// versus_corona_fade_link.cpp -- link context for versus_corona_fade.cpp: the callees whose
// register arguments link-time code generation chooses. Bodies are retail's unless marked.
#include "versus_corona_fade.h"

// The class test also reads two members of the object, which makes the link treat EDX as changed
// by the call. Retail's caller treats it so, although the 34 bytes at 0x74810 leave EDX alone.
// FAKEMATCH: the original is the same loop with the class test alone, 0x74810
__declspec(noinline) UTexture *CastTexture(UObject *Object)
{
    if (Object == 0)
        return 0;
    for (UClass *Class = Object->Class; Class != 0; Class = Class->SuperField)
        if (Class == &UTexture::PrivateStaticClass
            && ((INT *)Class)[((INT *)Object)[3]] != ((INT *)Object)[5])
            return (UTexture *)Object;
    return 0;
}

// 0x118000
__declspec(noinline) INT ULevel::GetActorIndex(AActor *Actor)
{
    for (INT i = 0; i < Actors.Num(); i++)
        if (Actors(i) == Actor)
            return i;
    return -1;
}

// Scaffolding for the link, not part of any unit.
UTexture *Driver_corona_fade_cast(UObject *Object) { return CastTexture(Object); }
INT Driver_corona_fade_index(ULevel *Level, AActor *Actor) { return Level->GetActorIndex(Actor); }
