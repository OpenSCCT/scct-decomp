// versus_sbase_pawn_net_relevant.cpp -- for which players an SBasePawn is replicated
#include "versus_sbase_pawn_moves.h"

// Whether Object is of a class or of one made from it. A class's product of primes is divisible by
// the prime of each class it is made from.
inline UBOOL IsKindOf(UObject *Object, UClass *SomeBase)
{
    return (!SomeBase || Object->Class == SomeBase)
        ? 1
        : Object->Class->PrimeProduct % SomeBase->Prime == 0;
}

// Marks a pawn as relevant to a player for this tick. The name is invented.
inline void MarkRelevant(APawn *Pawn, APlayerController *RealViewer, AActor *Viewer)
{
    Pawn->bCachedRelevant = 1;
    Pawn->NetRelevancyTime = Pawn->Level->TimeSeconds;
    Pawn->LastRealViewer = RealViewer;
    Pawn->LastViewer = Viewer;
}

// ASBasePawn::IsNetRelevantFor: the pawns in a grab are relevant together. One found relevant marks
// the others for this tick; one that is not follows what they were found to be.
UBOOL ASBasePawn::IsNetRelevantFor(APlayerController *RealViewer, AActor *Viewer,
                                   const FVector &SrcLocation)
{
    if (APawn::IsNetRelevantFor(RealViewer, Viewer, SrcLocation)) {
        if (m_PawnNoMoreGrabbed)
            MarkRelevant(m_PawnNoMoreGrabbed, RealViewer, Viewer);
        if (m_AttackTarget)
            MarkRelevant(m_AttackTarget, RealViewer, Viewer);
        if (m_AttackedBy)
            MarkRelevant(m_AttackedBy, RealViewer, Viewer);
        return 1;
    }
    if ((m_PawnNoMoreGrabbed && m_PawnNoMoreGrabbed->bCachedRelevant
            && m_PawnNoMoreGrabbed->NetRelevancyTime == Level->TimeSeconds
            && RealViewer == m_PawnNoMoreGrabbed->LastRealViewer
            && Viewer == m_PawnNoMoreGrabbed->LastViewer)
        || (m_AttackTarget && m_AttackTarget->bCachedRelevant
            && m_AttackTarget->NetRelevancyTime == Level->TimeSeconds
            && RealViewer == m_AttackTarget->LastRealViewer
            && Viewer == m_AttackTarget->LastViewer)
        || (m_AttackedBy && m_AttackedBy->bCachedRelevant
            && m_AttackedBy->NetRelevancyTime == Level->TimeSeconds
            && RealViewer == m_AttackedBy->LastRealViewer
            && Viewer == m_AttackedBy->LastViewer))
        return CacheNetRelevant(1, RealViewer, Viewer);
    if (UsedObject && IsKindOf(UsedObject, ASCamNetwork::StaticClass()) && bUsingCamNetwork)
        return CacheNetRelevant(1, RealViewer, Viewer);
    else
        return 0;
}
