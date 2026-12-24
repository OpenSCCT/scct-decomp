// level_object.cpp -- ULevel, making, saving and freeing a level and its spatial index
#include "../actor/volumes.h"
#include "../engine/client.h"
#include "../engine/editor_globals.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include "level.h"
#include "model.h"

// ULevelBase::Destroy: only the base part: the actors and the address free themselves in the destructor
void ULevelBase::Destroy()
{
    UObject::Destroy();
}

// ULevel::ShrinkLevel: gives back the memory the model does not use
void ULevel::ShrinkLevel()
{
    Model->ShrinkModel();
}

// ULevel::Modify: keeps the present state of the level and of the polygons of its model for an undo
void ULevel::Modify(UBOOL DoTransArrays)
{
    UObject::Modify();
    Model->ModifyPolys(0);
}

// ULevel::Destroy: frees the spatial index first
void ULevel::Destroy()
{
    if (Hash) {
        delete Hash;
        Hash = 0;
    }
    ULevelBase::Destroy();
}

// ULevel::VirtualSlot30: answers no; its purpose is unknown
UBOOL ULevel::VirtualSlot30(INT Option1, INT Option2)
{
    return 0;
}

// ULevel::SetActorCollision
//
// Makes the spatial index and puts the actors that move and collide into it, or takes them out and
// frees it.
void ULevel::SetActorCollision(UBOOL bCollision, UBOOL bKeepActors)
{
    if (bCollision) {
        if (!Hash) {
            Hash = NewCollisionHash();
            for (INT i = iFirstDynamicActor; i < Actors.Num(); i++)
                if (Actors(i) && Actors(i)->bUseCollision && !Actors(i)->bIsVolume)
                    Hash->AddActor(Actors(i));
            Hash->StaticActorTree = &StaticActorTree;
        }
    } else {
        StaticActorTree.Empty();
        if (Hash) {
            if (!bKeepActors)
                for (INT i = iFirstDynamicActor; i < Actors.Num(); i++)
                    if (Actors(i) && Actors(i)->bUseCollision && !Actors(i)->bIsVolume)
                        Hash->RemoveActor(Actors(i));
            delete Hash;
            Hash = 0;
        }
    }
}

// ULevel::BuildStaticActorTree: collects the actors that never move and collide, and the volumes
void ULevel::BuildStaticActorTree()
{
    StaticActorTree.Empty();
    for (INT i = 0; i < Actors.Num(); i++) {
        AActor *Actor = Actors(i);
        if (Actor && ((Actor->bStatic && Actor->bUseCollision) || Actor->bIsVolume) && !Actor->bDeleteMe
            && !Actor->bPendingDelete)
            StaticActorTree.AddActor(Actor);
    }
    StaticActorTree.unk_2c = 20.f;
    StaticActorTree.Build();
}

// ULevelBase::Serialize: the list of actors, which a transaction leaves out, and the address of the map
void ULevelBase::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    if (!Ar.IsTrans()) {
        INT Num = Actors.Num();
        INT Max = Num;
        Actors.CountBytes(Ar);
        Ar << Num << Max;
        if (Ar.IsLoading()) {
            Actors.Empty(Num);
            Actors.Add(Num);
        }
        for (INT i = 0; i < Actors.Num(); i++)
            Ar << Actors(i);
    }
    Ar << URL;
}

// ULevel::ULevel: a level without any content, for the loader
ULevel::ULevel()
    : unk_3a34(0), unk_3ab0(0), unk_3ab4(0), unk_3ab8(0), unk_3abc(0), unk_3ac0(0), unk_3ac4(0), unk_3ac8(0), unk_3acc(0)
{
}

// ULevel::ULevel
//
// An empty level with its info and the brush of the editor.
ULevel::ULevel(UEngine *InEngine, UBOOL InRootOutside)
    : ULevelBase(InEngine), unk_39a8(0), unk_3a34(0), unk_3ab0(0), unk_3ab4(0), unk_3ab8(0), unk_3abc(0),
      unk_3ac0(0), unk_3ac4(0), unk_3ac8(0), unk_3acc(0)
{
    SetFlags(RF_Transactional);
    Model = new (GetOuter()) UModel(0, InRootOutside);
    Model->SetFlags(RF_Transactional);
    unk_3ab0 = 0;
    unk_3ab4 = 0;
    unk_3ab8 = 0;
    unk_3abc = 0;

    UClass *InfoClass = StaticLoadClass(ALevelInfo::StaticClass(), 0, L"Echelon.EchelonLevelInfo", 0, 1, 0);
    if (InfoClass)
        SpawnActor(InfoClass, NAME_None, GDefaultVector, FRotator(0, 0, 0));

    ABrush *Brush = SpawnBrush();
    Brush->Brush = new (GetOuter(), L"Brush") UModel(Brush, 1);
    Brush->SetFlags(RF_Transactional | RF_NotForClient | RF_NotForServer);
    Brush->Brush->SetFlags(RF_Transactional | RF_NotForClient | RF_NotForServer);
    GetLevelInfo()->GetDefaultPhysicsVolume();
    if (!GUnk_11232798)
        HavokCreateWorld();
}
