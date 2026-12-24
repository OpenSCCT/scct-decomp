// emotion.h -- UEEmotion, the moods on a face
#ifndef CAMPAIGN_GAME_AI_EMOTION_H
#define CAMPAIGN_GAME_AI_EMOTION_H

#include "../../object/object.h"

class AEPawn;

// Echelon.EEmotion.EmotionQueue: 0xc bytes
struct FEmotionQueue {
    BYTE m_Emotion;
    FLOAT m_EmotionDuration;
    FLOAT m_EmotionRemainingTime;
};

// Echelon.EEmotion: 0xa4 bytes
class UEEmotion : public UObject {
public:
    TArrayNoInit<BYTE> m_EmotionsStrength;
    TArrayNoInit<FLOAT> m_EmotionTimeToReachStrength;
    TArrayNoInit<FLOAT> m_EmotionDuration;
    TArrayNoInit<FLOAT> m_EmotionFadeInTime;
    TArrayNoInit<BYTE> m_EmotionsStack;
    TArrayNoInit<BYTE> m_EmotionsStackRnd;
    TArrayNoInit<FLOAT> m_EmotionsStackTimeStamp;
    TArrayNoInit<BYTE> m_EmotionsStackPrio;
    TArrayNoInit<FName> m_EmotionsStackNotifyName;
    TArrayNoInit<FEmotionQueue> m_EmotionsStackSequenceQueue;
    AEPawn *ECharacter;

    virtual ~UEEmotion() { ConditionalDestroy(); }

    void Init();
    void Tick(FLOAT DeltaSeconds);
    void SetMoodIn(BYTE inEmotionIndex, BYTE inEmotionStrength, FLOAT in_InFadeTime,
        FLOAT in_InTime, FLOAT in_InDuration, UBOOL inReRandomized,
        FName in_notifyanimname = NAME_None);
    UBOOL RetrieveFacialInfo(INT in_index, INT in_numrnd, UBOOL &out_ispermanent,
        FName &out_animname);
    void AddOnStack(BYTE inEmotionIndex, BYTE inEmotionStrength, FLOAT in_InFadeTime,
        FLOAT in_InTime, FLOAT in_InDuration, FLOAT in_rndmood,
        FName in_notifyanimname = NAME_None);
    void AssignStackVal(INT in_stackind, BYTE inEmotionIndex, BYTE inEmotionStrength,
        FLOAT in_InFadeTime, FLOAT in_InTime, FLOAT in_InDuration, FLOAT in_rndmood, BYTE in_prio,
        FName in_notifyanimname = NAME_None);
    void RemoveFromStack(INT inStackIndex, UBOOL reinitmood);
    INT GetMoodIndexOnStack(INT in_Emotionindex);
    INT GetMoodIndexOnStackFromAnimNotify(FName in_notifyName);
    INT GetRandomFacialVal(INT in_index);
    INT CalculateRandFacialForMood(INT in_index);
    INT IsMomentaneousFacialPlaying(INT inEmotionIndex);
    void CheckForMomentaneousFacial();
    INT GetPriority(BYTE inEmotionIndex);
    void QueueEmotion(BYTE inEmotionIndex, FLOAT in_duration);
    void ClearAllEmotions();
    void ClearEmotionStack();
    void ClearEmotionQueue();

    void execSetMood(FFrame &Stack, void *const Result);
    void execUnSetMood(FFrame &Stack, void *const Result);
    void execIsFacialPlaying(FFrame &Stack, void *const Result);
    void execGetRemainingTime(FFrame &Stack, void *const Result);
    void execRandomizeSameMood(FFrame &Stack, void *const Result);
    void execInit(FFrame &Stack, void *const Result);
    void execClearAllEmotions(FFrame &Stack, void *const Result);

    // Functions of the class with an address. Parameters come from the script natives that call them.
    // 0x321e70
    UBOOL IsFacialPlaying(INT inEmotionIndex);
    // 0x322a50
    void SetMood(BYTE inEmotionIndex, BYTE inEmotionStrength, FLOAT in_InFadeTime, FLOAT in_InTime,
        FLOAT in_InDuration, UBOOL RandomizeIfAlreadythere, FName MoodName);

    DECLARE_LAZY_CLASS_IN(UEEmotion, L"Echelon")
};

#endif // CAMPAIGN_GAME_AI_EMOTION_H
