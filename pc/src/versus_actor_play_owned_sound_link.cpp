// versus_actor_play_owned_sound_link.cpp -- callees of AActor::execPlayOwnedSound, linked in as
// context
#include "versus_actor_owned_sound.h"

// Cast<APawn> (0xc20f0)
template<> __declspec(noinline) APawn *Cast<APawn>(UObject *Object)
{
    if (Object)
        for (UStruct *C = Object->Class; C; C = C->GetSuperStruct())
            if (C == &APawn::PrivateStaticClass)
                return (APawn *)Object;
    return 0;
}

// APawn::IsLocallyControlled (0xafe10, name invented)
__declspec(noinline) UBOOL APawn::IsLocallyControlled()
{
    if (Controller && Controller->LocalPlayerController())
        return 1;
    return 0;
}
