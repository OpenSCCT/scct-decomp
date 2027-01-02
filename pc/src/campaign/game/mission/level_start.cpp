// level_start.cpp -- AEchelonLevelInfo: what the level prepares before the first frame
#include "../../core/compiled_out_check.h"
#include "../../engine/client.h"
#include "../../engine/engine.h"
#include "../../engine/viewport.h"
#include "../../level/level.h"
#include "../../object/class.h"
#include "../../render/render_interface.h"
#include "../objects/base_door.h"
#include "../objects/gameplay_object.h"
#include "echelon_level_info.h"
#include "level_weather_views.h"

// AEchelonLevelInfo::PostBeginPlay: loads two classes, starts the weather and lists the doors with a portal. The C++
// block of the script class declares it.
void AEchelonLevelInfo::PostBeginPlay()
{
    AActor::PostBeginPlay();
    UObject::StaticLoadClass(AEGameplayObject::StaticClass(), 0, L"Echelon.EHackingGameplay", 0, 1, 0);
    UObject::StaticLoadClass(AEGameplayObject::StaticClass(), 0, L"EchelonIngredient.EPickLockSystem", 0, 1, 0);
    if (Weather && !((UWeatherMethods *)Weather)->IsEditorOnly()) {
        ((UWeatherMethods *)Weather)->Start(this, 1);
    } else if (!Weather) {
        if (XLevel && XLevel->Engine->Client && XLevel->Engine->Client->Viewports.Num()
            && XLevel->Engine->Client->Viewports(0) && XLevel->Engine->Client->Viewports(0)->RI) {
            FRenderInterface *RI = XLevel->Engine->Client->Viewports(0)->RI;
            RI->unk_160.First = 0;
            RI->unk_160.Second = 0;
            RI->unk_160.Alpha = 0.0f;
            RI->unk_160.unk_c = 0.0f;
            RI->unk_160.unk_10 = 0.0f;
        }
    }
    check(XLevel);
    for (INT i = XLevel->iFirstDynamicActor; i < XLevel->Actors.Num(); i++) {
        AEBaseDoor *Door = Cast<AEBaseDoor>(XLevel->Actors(i));
        if (Door && Door->Portal) {
            doorsLinkedToPortal.AddItem(Door);
            portalsBrush.AddUniqueItem(Door->Portal);
        }
    }
    LoadPlayerAnims();
}
