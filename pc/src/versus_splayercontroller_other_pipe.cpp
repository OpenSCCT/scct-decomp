// versus_splayercontroller_other_pipe.cpp -- the pipe behind the one a player climbs
#include "versus_sbase_launchers_layout.h"

extern "C" void *__cdecl _alloca(unsigned int Size);
#define appAlloca(Size) ((Size) == 0 ? 0 : _alloca(((Size) + 7) & ~7))

// The geometric elements in a box. Name invented.
inline TArray<FGeometricElement *> &FindElements(ULevel *Level, const FVector &Min,
                                                 const FVector &Max)
{
    Level->FoundElements.Empty();
    Level->GeometricIndex.Collect(Min, Max, Level->FoundElements);
    return Level->FoundElements;
}

// SBase.SPlayerController.CheckForOtherPipeV: the ends and the normal of a pipe behind the pawn's
void ASPlayerController::execCheckForOtherPipeV(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR_REF(vZipP1);
    P_GET_VECTOR_REF(vZipP2);
    P_GET_VECTOR_REF(vNormal);
    P_FINISH;
    *(UBOOL *)Result = 0;

    FLOAT Best = 10.0f;
    FVector Ahead = Pawn->Rotation.Vector();
    FVector Center = Pawn->Location + Ahead * (SBPawn->m_PipeArmsZone.X + 16.0f);
    TArray<FGeometricElement *> &Elements =
        FindElements(GetLevel(), Center - FVector(5.0f, 5.0f, 5.0f),
                     Center + FVector(5.0f, 5.0f, 5.0f));
    FGeometricElement *Nearest = 0;
    if (Elements.Num() > 0) {
        FLOAT *Distances = (FLOAT *)appAlloca(Elements.Num() * sizeof(FLOAT));
        for (INT i = 0; i < Elements.Num(); i++) {
            Distances[i] = Elements(i)->Distance(Center);
            if (Distances[i] < Best) {
                Best = Distances[i];
                Nearest = Elements(i);
            }
        }
        if (Nearest && Nearest->GetKind() == GE_Pipe) {
            *vZipP1 = ((FLedgeElement *)Nearest)->Start;
            *vZipP2 = ((FLedgeElement *)Nearest)->End;
            *vNormal = ((FLadderElement *)Nearest)->Side - ((FLedgeElement *)Nearest)->Start;
            *vNormal = vNormal->SafeNormal();
            *(UBOOL *)Result = 1;
        }
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
typedef void (ASPlayerController::*PlayerNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(PlayerNative);
void Driver_OtherPipe()
{
    Escape(&GMath);
    EscapeNative(&ASPlayerController::execCheckForOtherPipeV);
}
