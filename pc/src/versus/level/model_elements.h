// model_elements.h -- the elements of the arrays that a level model saves (Versus)
#ifndef VERSUS_LEVEL_MODEL_ELEMENTS_H
#define VERSUS_LEVEL_MODEL_ELEMENTS_H

// The includer brings TArray, FString and the headers of the archive and the math types. All names
// are placeholders; sizes and members follow the serializers.

#include "../core/memory_allocator.h"
#include "model_records.h"
#include "../math/vector_pair.h"

class FArchive;
class UObject;

#pragma pack(push, 4)

// Two records with the objects they keep alive (0x92420).
struct FRecordA {
    BYTE unk_0[0x18];
    UObject *ObjA;                      // 0x18
    UObject *ObjB;                      // 0x1c

    friend FArchive &operator<<(FArchive &Ar, FRecordA *R) { return Ar << R->ObjA << R->ObjB; }
};

struct FRecordB {
    FRecordA *Record;                   // 0x00
    UObject *Obj;                       // 0x04

    friend FArchive &operator<<(FArchive &Ar, FRecordB *R) { return Ar << R->Record << R->Obj; }
};

// A node: constructor 0x109e00, destructor 0xa8a40, serializer 0x107960.
struct UnnamedElement_5c {
    INT A, B, C, D;                     // 0x00
    FSphere Vec;                        // 0x10
    unsigned __int64 Bits;              // 0x20
    INT Index28, Index2c;               // 0x28, compact indices
    INT Index30, Index34, Index38;      // 0x30
    INT Value3c;                        // 0x3c
    TArray<FRecordB *> Records;         // 0x40
    SWORD Word4c, Word4e;               // 0x4c
    SWORD Word50, Word52;               // 0x50
    SWORD Word54, Word56;               // 0x54, compact indices
    BYTE Byte58, Byte59, Byte5a;        // 0x58
    BYTE Flags5b;                       // 0x5b

    UnnamedElement_5c();
    ~UnnamedElement_5c();
};

FArchive &operator<<(FArchive &Ar, UnnamedElement_5c &R);

struct FUnnamedShape_1077c0;
FArchive &operator<<(FArchive &Ar, FUnnamedShape_1077c0 *S);    // 0x107760

// A surface: serializer 0x107560.
struct UnnamedElement_2c {
    DWORD Data[4];                      // 0x00
    UObject *Object;                    // 0x10
    DWORD Flags;                        // 0x14
    _WORD Index[4];                     // 0x18
    FUnnamedShape_1077c0 *Shape;        // 0x20
    FLOAT SizeA;                        // 0x24
    FLOAT SizeB;                        // 0x28

    UnnamedElement_2c() {}
    ~UnnamedElement_2c()
    {
        if (Shape)
            GMalloc->Free(Shape);
    }
};

FArchive &operator<<(FArchive &Ar, UnnamedElement_2c &R);

// A number saved as a compact index, followed by an index that is always zero.
struct UnnamedWord_109d00 {
    SWORD Value;

    friend FArchive &operator<<(FArchive &Ar, UnnamedWord_109d00 &W)
    {
        INT V = W.Value;
        Ar << *(FCompactIndex *)&V;
        W.Value = V;
        V = 0;
        Ar << *(FCompactIndex *)&V;
        return Ar;
    }
};

// 0x28 bytes: serializer 0x10a480.
struct UnnamedItem_28 {
    FVector A;                          // 0x00
    FVector B;                          // 0x0c
    FLOAT C[4];                         // 0x18
};

// A render resource, constructor 0x10a250.
struct UnnamedResource_1c {
    virtual void VirtualSlot0();

    TArray<UnnamedItem_28> Items;       // 0x04
    unsigned __int64 CacheId;           // 0x10
    INT Revision;                       // 0x18

    UnnamedResource_1c();
};

// 0x38 bytes: constructor 0x10a220, destructor 0xa8c70, serializer 0x10a350.
struct UnnamedElement_38 {
    UnnamedResource_1c Res;             // 0x00
    INT Value1c;                        // 0x1c
    UObject *Object;                    // 0x20
    INT Value24;                        // 0x24
    INT Value28;                        // 0x28
    INT Value2c;                        // 0x2c
    INT Value30;                        // 0x30
    INT Value34;                        // 0x34

    UnnamedElement_38();
    ~UnnamedElement_38();
};

FArchive &operator<<(FArchive &Ar, UnnamedElement_38 &E);

// An array of 4-byte items: serializer 0xc3280.
struct UnnamedRecord_c : public FArray {
};

FArchive &operator<<(FArchive &Ar, UnnamedRecord_c &A);

// 0x18 bytes: constructor 0x10a6b0, destructor 0xa8df0, serializer 0xe5b80.
struct UnnamedVec_18 {
    BYTE unk_0[0x18];

    UnnamedVec_18();
    ~UnnamedVec_18();
};

FArchive &operator<<(FArchive &Ar, UnnamedVec_18 &V);

// 0x50 bytes, vtable 0x10c03ac8: constructor 0x10a5c0, serializer 0x10a6c0.
class UnnamedRecord_50 {
public:
    UnnamedRecord_50();
    ~UnnamedRecord_50();
    virtual void VirtualSlot0();

    UnnamedVec_18 V[2];                 // 0x04
    BYTE B34;                           // 0x34
    INT I38;                            // 0x38
    INT I3c;                            // 0x3c
    INT I40, I44;                       // 0x40
    INT I48;                            // 0x48
    BYTE B4c, B4d;                      // 0x4c
};

FArchive &operator<<(FArchive &Ar, UnnamedRecord_50 &R);

// 0x70 bytes, vtable 0x10c03b18: constructor 0x10a550, destructor 0xa8d90.
class UnnamedElement_70 {
public:
    virtual void VirtualSlot0();

    UObject *Object;                    // 0x04
    UnnamedRecord_c RecordA;            // 0x08
    UnnamedRecord_50 RecordB;           // 0x14
    unsigned __int64 Value64;           // 0x64
    INT Value6c;                        // 0x6c

    UnnamedElement_70();
    ~UnnamedElement_70();

    friend FArchive &operator<<(FArchive &Ar, UnnamedElement_70 &E)
    {
        Ar << E.Object << E.RecordA << E.Value64 << E.Value6c;
        if (Ar.Ver() >= 0x74)
            Ar << E.RecordB;
        return Ar;
    }
};

// 0x34 bytes: constructor 0xcd0e0, destructor 0xa4770, serializer 0x107440.
class FUnnamedEntry_34 {
public:
    UObject *Object;                    // 0x00
    TArray<BYTE> Array;                 // 0x04
    INT unk_10[9];                      // 0x10

    FUnnamedEntry_34();
    ~FUnnamedEntry_34();
};

FArchive &operator<<(FArchive &Ar, FUnnamedEntry_34 &E);

// 0xa4 bytes, vtable 0x10c03b80: constructor 0x109e10, serializer 0x109e80.
class FUnnamedRecord_109e80 {
public:
    FUnnamedRecord_109e80();
    ~FUnnamedRecord_109e80();
    virtual void VirtualSlot0();

    UObject *Object;                    // 0x04
    INT Indices[7];                     // 0x08
    INT Value24;                        // 0x24
    FMatrix Matrix;                     // 0x28
    FVector Vector68;                   // 0x68
    FVector Vector74;                   // 0x74
    FVector Vector80;                   // 0x80
    TArray<FUnnamedEntry_34> Entries;   // 0x8c
    TArray<INT> unk_98;                 // 0x98
};

FArchive &operator<<(FArchive &Ar, FUnnamedRecord_109e80 &R);

#pragma pack(pop)

#endif
