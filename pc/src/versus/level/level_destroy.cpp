// level_destroy.cpp -- ULevel::Destroy
// ULevel::Destroy, UnLevel.cpp.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../object/object.h"
#include "../core/containers.h"

inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }

class ULevel;
class FProjectorPrimitive;

// Reference-counted projector render info (UnProjector.cpp).
struct ALevelInfo_Stub { BYTE unk_0[0x3b0]; FLOAT TimeSeconds; };
struct AProjector_Stub { BYTE unk_0[0x1a0]; ALevelInfo_Stub *Level; };
class FProjectorRenderInfo {
public:
    AProjector_Stub *Projector;
    INT ReferenceCount;
    DWORD Field_08;
    DWORD Field_0C;
    double Field_10;
    void RemoveReference()
    {
        if (--ReferenceCount == 0)
            delete this;
    }
};

// Octree node (0x10 bytes) released recursively by retail 0x118440 / 0x1183c0.
class FOctreeNode {
public:
    TArray<void *> Items;
    FOctreeNode *Children;
    void RemoveAllActors(void *Tree);
    ~FOctreeNode();
};
class FCollisionOctree {
public:
    FOctreeNode *RootNode;
    ~FCollisionOctree()
    {
        RootNode->RemoveAllActors(this);
        delete RootNode;
    }
};

// Polymorphic helper owned at 0xec, released through its virtual destructor (slot 3).
class FLevelHelper_EC {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual ~FLevelHelper_EC();
};

// Global cleared by retail 0x112e60.
struct FCoronaRenderer;
extern FCoronaRenderer GCoronaRenderer;
// FAKEMATCH: the original is an ordinary member function; the link passes its
// object on the stack, which __stdcall imitates here.
void __stdcall ResetCoronaRenderer(FCoronaRenderer *G);

void __stdcall DetachProjector(FProjectorRenderInfo *Info, ULevel *Level, UBOOL bClear, UBOOL bStatic);

class ULevelBase : public UObject {
};

class ULevel : public ULevelBase {
public:
    BYTE unk_28[0xec - 0x28];
    FLevelHelper_EC *Field_EC;
    BYTE unk_f0[0x190 - 0xf0];
    double TimeSeconds_190;
    BYTE unk_198[0x3a48 - 0x198];
    FCollisionOctree *Field_3A48;
    BYTE unk_3a4c[0x4ab0 - 0x3a4c];
    TArray<FProjectorRenderInfo *> DynamicProjectors;
    TArray<TArray<FProjectorPrimitive *> *> Primitives_4ABC;
    TArray<TArray<FProjectorRenderInfo *> *> Projectors_4AC8;
    double Field_4AD4;
    virtual void Destroy();
};

void ULevel::Destroy()
{
    if (Field_3A48) {
        delete Field_3A48;
        Field_3A48 = 0;
    }
    for (INT i = 0; i < DynamicProjectors.Num(); i++) {
        DynamicProjectors(i)->RemoveReference();
        DetachProjector(DynamicProjectors(i), this, 1, 0);
    }
    ResetCoronaRenderer(&GCoronaRenderer);
    if (Field_EC) {
        delete Field_EC;
        Field_EC = 0;
    }
    ULevelBase::Destroy();
}

// Scaffolding for the link, not part of the units.
void RemoveItem(void *Array, INT Index, INT Count, INT ElementSize);
class FProjectorPrimitive { public: FProjectorRenderInfo *Info; ~FProjectorPrimitive(); };
void RemoveFromSet(void *Set, FProjectorRenderInfo **Key);
__declspec(noinline) void __stdcall DetachProjector(FProjectorRenderInfo *Info, ULevel *Level, UBOOL bClear, UBOOL bStatic)
{
    if (bClear) {
        Info->Field_08 = 0;
        Info->Field_0C = 0;
    } else {
        Info->Field_10 = Level->TimeSeconds_190 != 0.0 ? Info->Projector->Level->TimeSeconds : -1.0f;
    }
    if (!bStatic) {
        for (INT i = 0; i < Level->Primitives_4ABC.Num(); i++) {
            TArray<FProjectorPrimitive *> *List = Level->Primitives_4ABC(i);
            UBOOL AllMine = 1;
            for (INT j = 0; j < List->Num(); j++) {
                if ((*List)(j)->Info == Info) {
                    delete (*List)(j);
                    RemoveItem(List, j, 1, 4);
                    Info->RemoveReference();
                    while (j < List->Num()) {
                        FProjectorPrimitive *Prim = (*List)(j);
                        if (Prim->Info != Info) {
                            AllMine = 0;
                            break;
                        }
                        delete Prim;
                        RemoveItem(List, j, 1, 4);
                        Info->RemoveReference();
                    }
                    break;
                }
                AllMine = 0;
            }
            if (AllMine) {
                Level->Primitives_4ABC(i) = Level->Primitives_4ABC(Level->Primitives_4ABC.Num() - 1);
                RemoveItem(&Level->Primitives_4ABC, Level->Primitives_4ABC.Num() - 1, 1, 4);
                i--;
            }
        }
        for (INT k = 0; k < Level->Projectors_4AC8.Num(); k++) {
            TArray<FProjectorRenderInfo *> *L = Level->Projectors_4AC8(k);
            for (INT j = 0; j < L->Num(); j++) {
                if ((*L)(j) == Info) {
                    RemoveItem(L, j, 1, 4);
                    Info->RemoveReference();
                    break;
                }
            }
            if (L->Num() == 0) {
                Level->Projectors_4AC8(k) = Level->Projectors_4AC8(Level->Projectors_4AC8.Num() - 1);
                RemoveItem(&Level->Projectors_4AC8, Level->Projectors_4AC8.Num() - 1, 1, 4);
                k--;
            }
        }
    } else {
        Info->RemoveReference();
        FProjectorRenderInfo *Key = Info;
        RemoveFromSet(&Level->Field_4AD4, &Key);
    }
    Info->Projector = 0;
    Info->RemoveReference();
}
