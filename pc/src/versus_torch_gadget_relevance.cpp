// versus_torch_gadget_relevance.cpp -- which players a torch gadget concerns
#include "versus_actor_tick_layout.h"

// SBase.SGadTorche; only the function here is named.
class ASGadTorche : public AActor {
public:
    virtual UBOOL IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation);
};

// 0x198dd0: ASGadTorche::IsNetRelevantFor: whoever has to know of the pawn that carries it.
UBOOL ASGadTorche::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                    const FVector &SrcLocation)
{
    return Instigator->IsNetRelevantFor(RealViewer, Viewer, SrcLocation);
}
