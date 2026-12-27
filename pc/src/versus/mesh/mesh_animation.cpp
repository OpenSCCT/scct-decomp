// mesh_animation.cpp -- UMeshAnimation, the sequences of a skeleton and the movement of its bones
#include "../build.h"
#include "mesh_animation.h"
#include "../core/app_memzero.h"
#include "../core/archive.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

FMeshAnimSeq::~FMeshAnimSeq() {}

// Destroys the elements and keeps room for Slack new ones.
template <class T> void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

UMeshAnimation::~UMeshAnimation()
{
    ConditionalDestroy();
}

struct FAnimationRecord {
    TArray<INT> unk_0;
    INT         unk_c;
    TArray<INT> unk_10;
    TArray<INT> unk_1c;
    FLOAT       unk_28;                     // 1 at first
};

inline void *operator new(unsigned int Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

void UMeshAnimation::CreateRecord()
{
    if (!unk_50) {
        unk_50 = new(L"new") FAnimationRecord;
        appMemzero(unk_50, sizeof(*unk_50));
        unk_50->unk_28 = 1.f;
    }
}

FMeshAnimSeq *UMeshAnimation::GetAnimSeq(FName Name)
{
    for (INT Index = 0; Index < AnimSeqs.Num(); ++Index) {
        FMeshAnimSeq &Sequence = AnimSeqs(Index);
        if (Name == Sequence.Name)
            return &Sequence;
    }
    return 0;
}

MotionChunk *UMeshAnimation::GetMovement(FName Name)
{
    for (INT Index = 0; Index < AnimSeqs.Num(); ++Index)
        if (Name == AnimSeqs(Index).Name)
            return &Moves(Index);
    return 0;
}

template<class T> FArchive &operator<<(FArchive &Ar, TArray<T> &Array);

void UMeshAnimation::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << InternalVersion;
    Ar << RefBones;
    Ar << Moves;
    Ar << AnimSeqs;
}

// Slot 25 of the virtual table; no class has another body for it.
INT UMeshAnimation::VirtualSlot25(INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT, INT)
{
    return 0;
}

// Scaffolding for the link, not part of the units.
void Driver_MeshAnimation(FArchive &Ar, UMeshAnimation *Animation, INT Slack)
{
    Animation[0].UMeshAnimation::Serialize(Ar);
    Animation[1].UMeshAnimation::Serialize(Ar);
    Animation[0].AnimSeqs.Empty(Slack);
    Animation[1].AnimSeqs.Empty(0);
    Animation[2].AnimSeqs.Empty(Slack + 1);
}
