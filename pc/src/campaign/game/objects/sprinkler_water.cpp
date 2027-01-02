// sprinkler_water.cpp -- AESprinkler: turns the water on and off and keeps track of what stands in it
#include "../../engine/engine.h"
#include "../../engine/weather.h"
#include "../../level/level.h"
#include "../../math/app_math.h"
#include "../../object/class.h"
#include "../../particles/emitter.h"
#include "../../script/script_frame.h"
#include "../../sound/audio_subsystem.h"
#include "../../sound/noise.h"
#include "../mission/echelon_level_info.h"
#include "scaling_actor.h"
#include "sprinkler.h"

// VIEW: methods of UWeather, to be joined with engine/weather.h. The names are invented.
class UWeatherMethods : public UWeather {
public:
    UBOOL IsEditorOnly();                               // 0x12c7a0, always 0
    void Tick(FLOAT DeltaTime, ELevelTick TickType);    // 0x12e230
    void Start(AActor *LevelInfo, UBOOL bIsGlobal);     // 0x12e5f0
};

// AESprinkler::PostScriptDestroyed: overrides the virtual function in slot 61. The two falls of water go with the
// sprinkler.
void AESprinkler::PostScriptDestroyed()
{
    AEGameplayObject::PostScriptDestroyed();
    if (WaterSmall)
        XLevel->DestroyActor(WaterSmall);
    if (WaterBig)
        XLevel->DestroyActor(WaterBig);
}

// AESprinkler::ProcessDamage: overrides the virtual function in slot 169. Somebody can notice the damage.
void AESprinkler::ProcessDamage(INT Damage, const EDamageType &DamageType, const FVector &HitLocation,
    const FVector &HitNormal)
{
    AEGameplayObject::ProcessDamage(Damage, DamageType, HitLocation, HitNormal);
    ChangeType = 0x5f;
}

// AESprinkler::PostEditChange: overrides the virtual function in slot 16. The second phase of the weather lasts as
// long as the sprinkler works.
void AESprinkler::PostEditChange()
{
    if (Weather && Weather->weatherSequence.Num() >= 2)
        Weather->weatherSequence(1).duration = TotalDuration;
}

// AESprinkler::IsRainingOn: overrides the virtual function in slot 153. Whether a place is below the water.
UBOOL AESprinkler::IsRainingOn(FVector &_loc)
{
    if (eState == SPRST_Activated && (Location - _loc).SizeSquared2D() < CollisionRadius * CollisionRadius)
        return 1;
    return 0;
}

// AESprinkler::Tick: overrides the virtual function in slot 44. The weather goes on and the fire alarm sounds again
// every eight seconds.
UBOOL AESprinkler::Tick(FLOAT DeltaTime, ELevelTick TickType)
{
    if (Weather)
        ((UWeatherMethods *)Weather)->Tick(DeltaTime, TickType);
    if (!AEGameplayObject::Tick(DeltaTime, TickType))
        return 0;
    UpdateAttenuation();
    UpdateMovers();
    if (AlarmTimer >= 0.0f && PlayAlarm) {
        AlarmTimer += DeltaTime;
        if (AlarmTimer > 8.0f) {
            PlayActorSound(((AEchelonLevelInfo *)Level)->FireAlarmStopSound, 5, 0, 0, 0, 0);
            AlarmTimer = -1.0f;
        }
    }
    return 1;
}

// AESprinkler::PostEditLoad: overrides the virtual function in slot 46. Starts the weather of the sprinkler.
void AESprinkler::PostEditLoad()
{
    if (Weather && !((UWeatherMethods *)Weather)->IsEditorOnly())
        ((UWeatherMethods *)Weather)->Start(XLevel->Actors(0), 0);
}

// AESprinkler::UpdateAttenuation: overrides the virtual function in slot 180. Sets for everybody in the water how
// wet he becomes.
void AESprinkler::UpdateAttenuation()
{
    if (eState != SPRST_Activated)
        return;
    for (INT i = 0; i < Touching.Num(); i++) {
        AActor *Actor = Touching(i);
        if (Actor && !Actor->bStatic && (Actor->bIsPawn || Actor->bIsGamePlayObject)) {
            FLOAT Attenuation, Transit;
            GetRainAttenuation(Actor, &Attenuation, &Transit);
            Actor->materStateInterpol.Start(Actor->materStateInterpol.GetValue(), 1.0f - Attenuation, Transit, 0);
        }
    }
}

// AESprinkler::LinkedChangedActor: overrides the virtual function in slot 120. Lists the linked sprinklers as long as
// they do not lead back here.
void AESprinkler::LinkedChangedActor(TArray<AActor *> &LinkedChangedActor, UBOOL bRemovingFromList)
{
    LinkedChangedActor.ArrayNum = 0;
    if (bRemovingFromList)
        bDontAddChangedActor = 1;
    for (AESprinkler *Linked = LinkedSprinkler; Linked; Linked = Linked->LinkedSprinkler) {
        if (Linked == this)
            break;
        if (bRemovingFromList)
            Linked->bDontAddChangedActor = 1;
        LinkedChangedActor.AddItem(Linked);
    }
}

// AESprinkler::Deactivate: stops the water.
void AESprinkler::Deactivate()
{
    for (INT i = 0; i < Touching.Num(); i++) {
        AActor *Actor = Touching(i);
        if (Actor && !Actor->bStatic && (Actor->bIsPawn || Actor->bIsGamePlayObject)
                && eState == SPRST_Activated)
            Actor->UnTouchRain(Weather);
    }
    eState = SPRST_Dead;
    if (Weather) {
        Weather->SetWeatherFromIdx(2, 0);
        Weather->RunSequence = 1;
    }
    PlayActorSound(StopWater, 0, 0, 0, 0, 0);
    if (WaterSmall) {
        WaterSmall->SwitchState(SCALE_Out);
        WaterSmall = 0;
    }
    if (WaterBig) {
        WaterBig->SwitchState(SCALE_Out);
        WaterBig = 0;
    }
}
