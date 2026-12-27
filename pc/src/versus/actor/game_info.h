// game_info.h -- the rules of a match and the info actors that serve them
// Member names, types and offsets are those of the script packages. So are the class sizes.
#ifndef VERSUS_ACTOR_GAME_INFO_H
#define VERSUS_ACTOR_GAME_INFO_H

#include "info.h"
#include "../core/string_no_init.h"

class AAccessControl;
class ABroadcastHandler;
class AFileLog;
class AGameStats;

// Engine.GameInfo.VoiceChatterInfo
struct FVoiceChatterInfo {
    AController *Controller;
    BYTE Id;
};

// Engine.GameInfo, 0x4a4 bytes
class AGameInfo : public AInfo {
public:
    static void InternalConstructor(void *Mem);
    virtual ~AGameInfo();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Events: each calls the script function of its name.
    void eventInitGame(const FString &Options, FString &Error);
    void eventBroadcast(AActor *Sender, const FString &Msg, FName Type = NAME_None);
    void eventPreLogin(const FString &Options, const FString &Address, FString &FailCode);
    APlayerController *eventLogin(const FString &Portal, const FString &Options, FString &Error);
    void eventDetailChange();
    void eventPostLogin(APlayerController *NewPlayer);

    // Functions that scripts call.
    void execGetNetworkNumber(FFrame &Stack, void *const Result);
    void execParseKillMessage(FFrame &Stack, void *const Result);

    BITFIELD bRestartLevel : 1;
    BITFIELD bPauseable : 1;
    BITFIELD bWeaponStay : 1;
    BITFIELD bCanChangeSkin : 1;
    BITFIELD bTeamGame : 1;
    BITFIELD bGameEnded : 1;
    BITFIELD bOverTime : 1;
    BITFIELD bAlternateMode : 1;
    BITFIELD bCanViewOthers : 1;
    BITFIELD bDelayedStart : 1;
    BITFIELD bWaitingToStartMatch : 1;
    BITFIELD bChangeLevels : 1;
    BITFIELD bAlreadyChanged : 1;
    BITFIELD bLoggingGame : 1;
    BITFIELD bEnableStatLogging : 1;
    BITFIELD bAllowWeaponThrowing : 1;
    FLOAT GameDifficulty;
    INT GoreLevel;
    FLOAT AutoAim;
    FLOAT GameSpeed;
    FLOAT StartTime;
    FName ScoreBoardType;
    FStringNoInit BotMenuType;
    FStringNoInit RulesMenuType;
    FStringNoInit SettingsMenuType;
    FStringNoInit GameUMenuType;
    FStringNoInit MultiplayerUMenuType;
    FStringNoInit GameOptionsMenuType;
    FStringNoInit MapPrefix;
    FStringNoInit BeaconName;
    INT MaxSpectators;
    INT NumSpectators;
    INT MaxPlayers;
    INT NumPlayers;
    INT CurrentID;
    FStringNoInit DefaultPlayerName;
    FStringNoInit GameName;
    FLOAT FearCostFallOff;
    INT TimeLimit;
    UClass *DeathMessageClass;
    UClass *GameMessageClass;
    FName OtherMesgGroup;
    AAccessControl *AccessControl;
    ABroadcastHandler *BroadcastHandler;
    UClass *PlayerControllerClass;
    UClass *GameReplicationInfoClass;
    AGameReplicationInfo *GameReplicationInfo;
    BITFIELD bWelcomePending : 1;
    AGameStats *GameStats;
    UClass *GameStatsClass;
    TArrayNoInit<FVoiceChatterInfo> VoiceChatters;
    UClass *SecurityClass;
    FStringNoInit ScreenShotName;
    FStringNoInit DecoTextName;
    FStringNoInit Acronym;
    FStringNoInit GIPropsDisplayText[11];
    FStringNoInit GIPropsExtras[2];
};

// Engine.GameStats, 0x300 bytes
class AGameStats : public AInfo {
public:
    virtual ~AGameStats();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execGetMapFileName(FFrame &Stack, void *const Result);
    void execGetStatsIdentifier(FFrame &Stack, void *const Result);

    AFileLog *TempLog;
    AGameReplicationInfo *GRI;
};

// Engine.FileLog, 0x308 bytes
class AFileLog : public AInfo {
public:
    virtual ~AFileLog();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execCloseLog(FFrame &Stack, void *const Result);
    void execLogf(FFrame &Stack, void *const Result);
    void execOpenLog(FFrame &Stack, void *const Result);

    INT LogAr;
    FStringNoInit LogFileName;
};

// Engine.Security, 0x314 bytes
class ASecurity : public AInfo {
public:
    static void InternalConstructor(void *Mem);
    virtual ~ASecurity();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    // Functions that scripts call.
    void execNativePerform(FFrame &Stack, void *const Result);

    INT LastType;
    FStringNoInit LastParams[2];
};

// Engine.LocalMessage, 0x314 bytes
class ALocalMessage : public AInfo {
public:
    virtual ~ALocalMessage();

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    BITFIELD bComplexString : 1;
    BITFIELD bIsSpecial : 1;
    BITFIELD bIsUnique : 1;
    BITFIELD bIsConsoleMessage : 1;
    BITFIELD bFadeMessage : 1;
    BITFIELD bBeep : 1;
    BITFIELD bOffsetYPos : 1;
    BITFIELD bCenter : 1;
    BITFIELD bFromBottom : 1;
    INT Lifetime;
    UClass *ChildMessage;
    FColor DrawColor;
    FLOAT XPos;
    FLOAT YPos;
    INT FontSize;
};

#endif
