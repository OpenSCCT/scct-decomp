// versus_sbase_defense_engine.h -- the engine and camera classes the functions of the guards,
// their weapons and the pawn interactions use beside those of versus_sbase_defense_layout.h
#ifndef VERSUS_SBASE_DEFENSE_ENGINE_H
#define VERSUS_SBASE_DEFENSE_ENGINE_H

#include "versus_sbase_defense_layout.h"

// The enumerated values the functions use, with the packages' names.
enum { ECM_SecondPerson = 4, ECM_SecondPersonCr };

// SBase.SPlayerCam; only the camera mode is laid out here.
class ASPlayerCam : public UObject {
public:
    BYTE unk_28[0x17c0 - 0x28];
    BYTE m_camMode;
};

struct ASMateInteraction_eventReplicateMate_Parms {
    ASBasePawn *Mate;
};

struct ASFlag_eventCheckDropZone_Parms {
    AActor *A;
    UBOOL   ReturnValue;
};

#endif // VERSUS_SBASE_DEFENSE_ENGINE_H
