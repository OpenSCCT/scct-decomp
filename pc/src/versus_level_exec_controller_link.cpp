// versus_level_exec_controller_link.cpp -- the class test at 0xf8d10, linked in as context
//
// The body of the recorded unit in versus_vd5_item_0268.cpp, under the level's own types.
#include "versus_build.h"
#include "unreal_types.h"


class UClass {
public:
    unsigned char unk_0[0x10c];
    DWORD         Prime;
    DWORD         PrimeProduct;
};

class AActor {
public:
    unsigned char unk_0[0x24];
    UClass       *Class;
};

class ULevel {
public:
    UBOOL IsControllerActor(AActor *Actor);
};

extern UClass *GClass_f5250_B;

#pragma auto_inline(off)
UBOOL ULevel::IsControllerActor(AActor *Actor)
{
    if (GClass_f5250_B) {
        if (Actor->Class != GClass_f5250_B)
            return Actor->Class->PrimeProduct % GClass_f5250_B->Prime == 0;
        return 1;
    }
    return 0;
}

void Escape(void *);
void Driver_IsControllerActor(ULevel *Level, AActor *const *Actors)
{
    Escape(&GClass_f5250_B);
    Escape(reinterpret_cast<void *>(Level->IsControllerActor(Actors[0])));
    Escape(reinterpret_cast<void *>(Level->IsControllerActor(Actors[1])));
}
