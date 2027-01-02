// skin_section_archives.cpp -- how a package stores the sections of a skin and the movement recorded with a mesh
#include "skeletal_views.h"
#include "../core/array_archive.h"

FArchive &operator<<(FArchive &Ar, TArray<FSkinVertex> &Array);                             // 0xe44a0
FArchive &operator<<(FArchive &Ar, TArray<FString> &Array);                                 // 0xf32a0
FArchive &operator<<(FArchive &Ar, TArray<TMapBase<BYTE, BYTE>::TPair> &Pairs);             // 0xe49d0

FArchive &operator<<(FArchive &Ar, FString &String);                                        // 0x3ce480
// The places for one more element. Retail calls them in the code of this file.
void *operator new(size_t Size, TArray<FSkinSection> &Array);                               // 0xda4f0
void *operator new(size_t Size, TArray<FNumberedList> &Array);                              // 0xdefa0

inline FArchive &operator<<(FArchive &Ar, TMap<BYTE, BYTE> &Map)
{
    Ar << Map.Pairs;
    if (Ar.IsLoading())
        Map.Rehash();
    return Ar;
}

// operator<<: the vertices of a stream with their revision
inline FArchive &operator<<(FArchive &Ar, FSkinVertexStream &Stream)
{
    return Ar << Stream.Vertices << Stream.Revision;
}
extern FArchive &(*const WriteStream)(FArchive &, FSkinVertexStream &) = operator<<;

// operator<<: a section. Packages before version 80 lack the last two numbers.
FArchive &operator<<(FArchive &Ar, FSkinSection &Section)
{
    Ar << Section.LodMaterial << Section.unk_2 << Section.unk_4 << Section.unk_6 << Section.unk_8 << Section.unk_a
       << Section.unk_c << Section.unk_e << Section.unk_10;
    if (!Ar.IsPersistent() && Ar.GetPackageVer() < 67) {
        if (Ar.GetPackageVer() >= 59)
            Ar << Section.IndexBuffer;
        else
            Ar << Section.Stream << Section.IndexBuffer;
    }
    if (Ar.GetPackageVer() < 67) {
        if (Ar.GetPackageVer() >= 59) {
            Ar << Section.Stream;
            Ar << Section.BonePalette;
        }
    } else
        Ar << Section.BonePalette;
    if (Ar.GetPackageVer() >= 80)
        return Ar << Section.unk_12 << Section.unk_14;
    Section.unk_12 = Section.unk_10;
    Section.unk_14 = 0;
    Section.unk_2 = Section.unk_e * 3;
    return Ar;
}

// operator<<: the sections of a mesh as old packages have them
FArchive &operator<<(FArchive &Ar, FSkinLevel &Level)
{
    return Ar << Level.unk_0 << Level.IndexBuffer << Level.Sections;
}

// operator<<: a list of numbers with one more number
inline FArchive &operator<<(FArchive &Ar, FNumberedList &List)
{
    return Ar << List.Numbers << List.unk_c;
}

// operator<<: the lists of a mesh
template FArchive &operator<<(FArchive &Ar, TArray<FNumberedList> &Array);

inline FArchive &operator<<(FArchive &Ar, FQuat &Quat)
{
    return Ar << Quat.X << Quat.Y << Quat.Z << Quat.W;
}
inline FArchive &operator<<(FArchive &Ar, FPlaceAndTurn &Place)
{
    return Ar << Place.Position << Place.Quat;
}

// Retail calls the iterator that constructs the places of a frame. Only functions marked inline are expanded here.
#pragma auto_inline(off)

// operator<<: a recorded movement
FArchive &operator<<(FArchive &Ar, FBoneRecording &Recording)
{
    Ar << Recording.NumFrames;
    Ar << Recording.NumBones;
    Ar << Recording.BoneNames;
    Ar << Recording.Title;
    if (Ar.IsLoading() && Recording.NumFrames) {
        Recording.Frames = new(L"CBonePosition") FPlaceAndTurn *[Recording.NumFrames];
        for (INT i = 0; i < Recording.NumFrames; i++)
            Recording.Frames[i] = new(L"CBonePosition") FPlaceAndTurn[Recording.NumBones];
    }
    for (INT i = 0; i < Recording.NumFrames; i++)
        for (INT j = 0; j < Recording.NumBones; j++)
            Ar << Recording.Frames[i][j];
    return Ar;
}

// FBoneRecording::~FBoneRecording
FBoneRecording::~FBoneRecording()
{
    if (Frames) {
        for (INT i = 0; i < NumFrames; i++)
            GMalloc->Free(Frames[i]);
        GMalloc->Free(Frames);
        Frames = 0;
        NumFrames = 0;
        NumBones = 0;
    }
}
