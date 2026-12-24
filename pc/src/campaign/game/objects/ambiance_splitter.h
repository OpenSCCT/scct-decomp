// ambiance_splitter.h -- AEAmbianceSplitter
#ifndef CAMPAIGN_GAME_OBJECTS_AMBIANCE_SPLITTER_H
#define CAMPAIGN_GAME_OBJECTS_AMBIANCE_SPLITTER_H

#include "../../actor/actor.h"

class AActor;
class AZoneInfo;

// Echelon.EAmbianceSplitter: 0x320 bytes, 166 virtual functions
class AEAmbianceSplitter : public AActor {
public:
    TArrayNoInit<AZoneInfo *> ZonesA;
    TArrayNoInit<AZoneInfo *> ZonesB;
    TArrayNoInit<AActor *> LinkedDoors;
    FLOAT AmbianceRadiusA;
    FLOAT AmbianceRadiusB;
    FLOAT FadeInTimeA;
    BYTE FadeInCurveA;  // ESoundFadeType
    FLOAT FadeOutTimeA;
    BYTE FadeOutCurveA;  // ESoundFadeType
    FLOAT Minimum_dBValueA;
    FLOAT MinimumDoor_dBValueA;
    FLOAT FadeInTimeB;
    BYTE FadeInCurveB;  // ESoundFadeType
    FLOAT FadeOutTimeB;
    BYTE FadeOutCurveB;  // ESoundFadeType
    FLOAT Minimum_dBValueB;
    FLOAT MinimumDoor_dBValueB;
    BYTE SplitterType;  // ESplitterType
    FLOAT Door_dBPad;
    BYTE AmbianceFilterPreset;  // ESoundOccluderType
    DWORD VolumeSplitter : 1;

    virtual ~AEAmbianceSplitter() { ConditionalDestroy(); }

    DECLARE_LAZY_CLASS_IN(AEAmbianceSplitter, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_AMBIANCE_SPLITTER_H
