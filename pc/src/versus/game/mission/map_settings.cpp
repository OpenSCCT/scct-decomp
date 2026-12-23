// map_settings.cpp -- the settings a server keeps for each map
#include "../../build.h"
#include "../../object/object_unmerged.h"
#include "../../core/memory_allocator.h"
#include "../../object/object_destroy.h"
#include "../../core/containers.h"
#include "../../core/array_free.h"
#include "../../core/array_destroy.h"

template<class T> void TArray<T>::Remove(INT Index, INT Count) {
    for (INT i = Index; i < Index + Count; ++i)
        ((T *)Data)[i].~T();
    FArray::Remove(Index, Count, sizeof(T));
}

// Member names and declaration order follow the shipped SBase.SMapSettings structs.
struct FGameModeInfo {
    INT TimeLimit, ScoreLimit, SpiesLives, RespawnTime, SentriesLives, Handicap, NumDisksMax;
    BYTE GameModeId;  // Reflected EGameMode.
};

struct FGameModeInfoStrings {
    FString ExplicationModeSpy;
    FString ExplicationModeSentry;
    FString ExpliModeInBriefSpy;
    FString LegendModeInBriefSpy;
    FString ExpliModeInBriefSentry;
    FString LegendModeInBriefSentry;
};

class USMapSettings : public UObject {
public:
    virtual ~USMapSettings();
    FString MapName, LegendMap, LegendMapInBrief, ExpliMapInBriefSpy, ExpliMapInBriefSentry;
    INT IsAmateur;
    TArray<FGameModeInfo> Modes;
    TArray<FGameModeInfoStrings> ModesStrings;
};

USMapSettings::~USMapSettings()
{
    ConditionalDestroy();
}

typedef char GameModeInfo_size[sizeof(FGameModeInfo) == 32 ? 1 : -1];
typedef char GameModeInfoStrings_size[sizeof(FGameModeInfoStrings) == 72 ? 1 : -1];
typedef char MapSettings_size[sizeof(USMapSettings) == 0x80 ? 1 : -1];
