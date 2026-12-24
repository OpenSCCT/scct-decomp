// speech_dispatcher.h -- AESpeechDispatcher
#ifndef CAMPAIGN_GAME_MISSION_SPEECH_DISPATCHER_H
#define CAMPAIGN_GAME_MISSION_SPEECH_DISPATCHER_H

#include "../../actor/actor.h"

class UClass;
class AActor;
class AEPattern;
class AEPawn;

enum eSpeechType {
    eSPEECH_Interrogation,
    eSPEECH_Conversation,
    eSPEECH_Both,
};

// Echelon.ESpeechDispatcher.stSpeechInfo: 0x10 bytes
struct FstSpeechInfo {
    UClass *SpeechClass;  // class<Echelon.EPattern>
    BYTE SpeechType;  // eSpeechType
    DWORD bDispatched : 1;
    AEPattern *SpeechObj;
};

// Echelon.ESpeechDispatcher: 0x2d0 bytes, 166 virtual functions
class AESpeechDispatcher : public AActor {
public:
    TArrayNoInit<FstSpeechInfo> SpeechInfos;
    TArrayNoInit<AEPawn *> Speechers;
    DWORD bActive : 1;

    virtual ~AESpeechDispatcher() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PreBeginPlay();
    virtual void ReplaceActorWithNewActor(AActor *Actor, AActor *NewActor);

    void InitDispatcher();
    UBOOL SpeechAvailable(const eSpeechType &type);
    void GetSpeech(AEPawn *npc, const eSpeechType &type, AEPattern **speech);

    DECLARE_LAZY_CLASS_IN(AESpeechDispatcher, L"Echelon")
};

#endif // CAMPAIGN_GAME_MISSION_SPEECH_DISPATCHER_H
