// projector_detach_render_info.cpp -- taking a projector off everything it was projected on

#include "projector_detach_types.h"

// FProjectorRenderInfo::Detach: ends the projection at once or lets it fade, then drops every
// reference the level holds. A primitive's list that held nothing else leaves the level with it.
void FProjectorRenderInfo::Detach(ULevel *Level, UBOOL Force, UBOOL bDynamicAttach)
{
    if (Force) {
        LastRenderTime = 0.0;
    } else {
        Expires = Level->unk_190 != 0.0 ? Projector->Level->TimeSeconds : -1.f;
    }

    if (!bDynamicAttach) {
        for (INT i = 0; i < Level->PrimitiveProjectors.Num(); i++) {
            TArray<FStaticProjectorInfo *> *List = Level->PrimitiveProjectors(i);
            UBOOL bOnlyThis = 1;
            INT j;
            for (j = 0; j < List->Num(); j++) {
                if ((*List)(j)->RenderInfo == this) {
                    delete (*List)(j);
                    List->Remove(j);
                    RemoveReference();
                    while (j < List->Num()) {
                        if ((*List)(j)->RenderInfo != this) {
                            bOnlyThis = 0;
                            break;
                        }
                        delete (*List)(j);
                        List->Remove(j);
                        RemoveReference();
                    }
                    break;
                }
                bOnlyThis = 0;
            }
            if (bOnlyThis) {
                Level->PrimitiveProjectors(i) =
                    Level->PrimitiveProjectors(Level->PrimitiveProjectors.Num() - 1);
                Level->PrimitiveProjectors.Remove(Level->PrimitiveProjectors.Num() - 1);
                i--;
            }
        }
        for (INT k = 0; k < Level->ActorProjectors.Num(); k++) {
            TArray<FProjectorRenderInfo *> *List = Level->ActorProjectors(k);
            for (INT j = 0; j < List->Num(); j++) {
                if ((*List)(j) == this) {
                    List->Remove(j);
                    RemoveReference();
                    break;
                }
            }
            if (List->Num() == 0) {
                Level->ActorProjectors(k) =
                    Level->ActorProjectors(Level->ActorProjectors.Num() - 1);
                Level->ActorProjectors.Remove(Level->ActorProjectors.Num() - 1);
                k--;
            }
        }
    } else {
        RemoveReference();
        Projector->XLevel->DynamicAttachProjectors.RemoveItem(this);
    }

    Projector = NULL;
    RemoveReference();
}

// AProjector::Detach
void AProjector::Detach(UBOOL Force)
{
    if (!RenderInfo)
        return;
    RenderInfo->Detach(XLevel, Force, bDynamicAttach);
    if (!bDynamicAttach && !bLevelStatic) {
        for (INT i = 0; i < XLevel->AttachedProjectors.Num(); i++) {
            if (XLevel->AttachedProjectors(i) == RenderInfo) {
                INT Last = XLevel->AttachedProjectors.Num() - 1;
                XLevel->AttachedProjectors(i) = XLevel->AttachedProjectors(Last);
                XLevel->AttachedProjectors.Remove(Last);
                break;
            }
        }
    }
    RenderInfo = NULL;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_Detach(AProjector *Projector, UBOOL Force)
{
    Escape(&GMalloc);
    Projector->AProjector::Detach(Force);
}
void Driver_DetachInfo(FProjectorRenderInfo *Info, ULevel *Level, UBOOL Force)
{
    Info->Detach(Level, Force, 0);
}

// The link reads the functions below as context. Other sources record them.

// TArray<T>::RemoveItem
template <class T> __declspec(noinline) INT TArray<T>::RemoveItem(const T &Item)
{
    INT OriginalNum = ArrayNum;
    for (INT Index = 0; Index < ArrayNum; Index++)
        if ((*this)(Index) == Item)
            Remove(Index--);
    return OriginalNum - ArrayNum;
}
template INT TArray<FProjectorRenderInfo *>::RemoveItem(FProjectorRenderInfo *const &Item);
