// versus_static_mesh_elements.h -- elements of the arrays that a static mesh instance saves (Versus)
#ifndef VERSUS_STATIC_MESH_ELEMENTS_H
#define VERSUS_STATIC_MESH_ELEMENTS_H

// The includer brings TArray and FColor. The names are placeholders after the functions listed.

class FArchive;
class UObject;

// 0x14 bytes: constructor 0xcd0e0, destructor 0xa4770, serializer 0xcd0f0.
struct FUnnamedElem_a4770 {
    UObject *Object;                    // 0x00
    TArray<BYTE> Bytes;                 // 0x04
    INT Value;                          // 0x10

    FUnnamedElem_a4770();
    ~FUnnamedElem_a4770();
    friend FArchive &operator<<(FArchive &Ar, FUnnamedElem_a4770 &E);
};

FArchive &operator<<(FArchive &Ar, TArray<FColor> &A);          // 0xf48e0

// 0x1c bytes, vtable 0x10c037ac: constructor 0x1128d0, destructor 0xa4780.
#pragma pack(push, 4)
struct FUnnamedElem_a128d0 {
    TArray<FColor> Colors;              // 0x04
    unsigned __int64 Id;                // 0x10
    INT Value;                          // 0x18

    FUnnamedElem_a128d0();
    virtual ~FUnnamedElem_a128d0();
    friend FArchive &operator<<(FArchive &Ar, FUnnamedElem_a128d0 &E)
    {
        return Ar << E.Colors << E.Value;
    }
};
#pragma pack(pop)

#endif
