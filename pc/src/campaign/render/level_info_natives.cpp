// level_info_natives.cpp -- script natives of ALevelInfo: pattern events, rumble, totals and addresses.

#include "../script/script_params.h"
#include "../engine/game_info_class.h"
#include "../level/level.h"

// VIEW: part of APlayerController, to be joined with actor/controllers.h
class APlayerController {
public:
    void eventRumbleShake(FLOAT duration, FLOAT Strength, FLOAT Buildup);       // 0x1a7ee0
    void eventRumbleVibrate(FLOAT duration, FLOAT Strength, FLOAT Buildup);     // 0x1a7f30
};

// ALevelInfo::execSendPatternEvent
void ALevelInfo::execSendPatternEvent(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(PatternID);
    P_GET_NAME(JumpLabel);
    P_GET_OBJECT_OPTX(AController, PlayerController, 0);
    P_FINISH;
    sendPatternEvent(PatternID, JumpLabel, PlayerController);
}

// ALevelInfo::execTriggerDynamicEvent
void ALevelInfo::execTriggerDynamicEvent(FFrame &Stack, RESULT_DECL)
{
    P_GET_NAME(DynamicEventName);
    P_GET_UBOOL_OPTX(bOnDestroy, 0);
    P_FINISH;
    TriggerDynamicEvent(DynamicEventName, bOnDestroy);
}

// ALevelInfo::execAddTotals
void ALevelInfo::execAddTotals(FFrame &Stack, RESULT_DECL)
{
    P_GET_BYTE(Type);
    P_GET_FLOAT(delta);
    P_FINISH;
}

// ALevelInfo::RumbleShake: lets the gamepad of the first player shake.
void ALevelInfo::RumbleShake(FLOAT duration, FLOAT Strength, FLOAT Buildup)
{
    if (Level->Game->pPlayerList.Num() > 0)
        Level->Game->pPlayerList(0)->eventRumbleShake(duration, Strength, Buildup);
}

// ALevelInfo::RumbleVibrate: lets the gamepad of the first player vibrate.
void ALevelInfo::RumbleVibrate(FLOAT duration, FLOAT Strength, FLOAT Buildup)
{
    if (Level->Game->pPlayerList.Num() > 0)
        Level->Game->pPlayerList(0)->eventRumbleVibrate(duration, Strength, Buildup);
}

// ALevelInfo::execRumbleShake
void ALevelInfo::execRumbleShake(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(duration);
    P_GET_FLOAT(Strength);
    P_GET_FLOAT_OPTX(Buildup, 0.0f);
    P_FINISH;
    RumbleShake(duration, Strength, Buildup);
}

// ALevelInfo::execRumbleVibrate
void ALevelInfo::execRumbleVibrate(FFrame &Stack, RESULT_DECL)
{
    P_GET_FLOAT(duration);
    P_GET_FLOAT(Strength);
    P_GET_FLOAT_OPTX(Buildup, 0.0f);
    P_FINISH;
    RumbleVibrate(duration, Strength, Buildup);
}

// ALevelInfo::execGetLocalURL
void ALevelInfo::execGetLocalURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    ULevel *MyLevel = XLevel;
    *(FString *)Result = MyLevel->URL.String();
}

// ALevelInfo::execGetAddressURL
void ALevelInfo::execGetAddressURL(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = FString::Printf(L"%s:%i", *XLevel->URL.Host, XLevel->URL.Port);
}
