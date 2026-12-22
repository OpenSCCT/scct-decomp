// versus_tazer_emitter_replication.cpp -- replication list of the tazer beam
#include "versus_sbase_defense_replication.h"

// SBase.STazerEmitter: 0x308 bytes
class ASTazerEmitter : public AEffects {
public:
    virtual INT *GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                     UPackageMap *Map, UActorChannel *Channel);
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }

    ASPAWNDEFENSE *PawnOwner;
    ASBasePawn *PawnTarget;
    FLOAT LaserLenghtWithoutPawn;
    FLOAT fDefaultLength;
};

// ASTazerEmitter::GetOptimizedRepList
INT *ASTazerEmitter::GetOptimizedRepList(BYTE *Recent, FPropertyRetirement *Retire, INT *Ptr,
                                         UPackageMap *Map, UActorChannel *Channel)
{
    Ptr = AActor::GetOptimizedRepList(Recent, Retire, Ptr, Map, Channel);
    if ((StaticClass()->ClassCastFlags & CLASS_NativeReplication) && Role == ROLE_Authority) {
        DOREP(ASTazerEmitter, PawnOwner);
        DOREP(ASTazerEmitter, PawnTarget);
        DOREP(ASTazerEmitter, fDefaultLength);
    }
    return Ptr;
}
