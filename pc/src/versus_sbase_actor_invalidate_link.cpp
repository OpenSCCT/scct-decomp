// versus_sbase_actor_invalidate_link.cpp -- functions the damage of a game play object calls, as
// context for it: the field lookup of the script functions, what drops an actor's render data, and
// AActor::SetCollisionSize

// ULevel::SpawnActor was compiled with FName declared a structure, which its caller follows.
struct FName;

#include "versus_sbase_hud_layout.h"

// FindFieldInHash (retail 0x158d0): looks a field up by name in a structure's field hash and then
// in its parents'.
UObject *__stdcall FindFieldInHash(UStruct *Struct, FFieldHash *Hash, FName InName)
{
    for (;;) {
        if (Hash->HashCount) {
            FFieldHashEntry *Entry = &Hash->Entries[(Hash->HashCount - 1) & InName.Index];
            for (UObject *Field = Entry->Field; Field; Field = Entry->Field) {
                if (Field->Name == InName)
                    return Field;
                if (!Entry->Next)
                    break;
                Entry = &Hash->Entries[Entry->Next];
            }
        }
        UStruct *Super = Struct->GetSuperStruct();
        if (!Super)
            return 0;
        Struct = Super;
        Hash = &((UState *)Struct)->FieldHash;
    }
}

void DropFromLeaf(ULevel *Level, INT Leaf, AActor *Actor);      // name invented

// FAKEMATCH: the original is 0x90de0, which takes the actor out of the lists of its leaves
__declspec(noinline) void AActor::UnkFunc_10990de0()
{
    RenderRevision++;
    if (LatentFloat)
        for (INT i = 0; i < Leaves.Num(); i++)
            DropFromLeaf(XLevel, Leaves(i), this);
}

// The class test by primes (retail 0x92b40): it only reads, so its callers keep what they have
// loaded.
__declspec(noinline) UBOOL UObject::IsKindOfClass(UClass *SomeBase) const
{
    if (!SomeBase || Class == SomeBase)
        return 1;
    return Class->PrimeProduct % SomeBase->Prime == 0;
}

// AActor::SetCollisionSize (retail 0x90300)
__declspec(noinline) void AActor::SetCollisionSize(FLOAT NewRadius, FLOAT NewHeight)
{
    if (bCollideActors && XLevel && XLevel->Hash)
        XLevel->Hash->RemoveActor(this);
    CollisionRadius = NewRadius;
    CollisionHeight = NewHeight;
    if (bCollideActors && XLevel && XLevel->Hash)
        XLevel->Hash->AddActor(this);
    bNetDirty = 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ActorInvalidate(AActor *A, UState *S, UState *T, FName N, FName M)
{
    Escape(FindFieldInHash(S, &S->FieldHash, N)); Escape(FindFieldInHash(T, &T->FieldHash, M));
    Escape(FindFieldInHash(S, &S->FieldHash, M)); Escape(FindFieldInHash(T, &T->FieldHash, N));
    UBOOL (UObject::*Test)(UClass *) const = &UObject::IsKindOfClass;
    Escape(&Test);
    A->UnkFunc_10990de0(); Escape(A); A[1].UnkFunc_10990de0();
    A->SetCollisionSize(A->DrawScale3D.X, A->DrawScale3D.Y);
}
