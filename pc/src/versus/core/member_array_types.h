// member_array_types.h -- member and parent types of the engine classes whose
// destructors own several dynamic arrays
//
// An element type named FElement_<size> is not identified: only its size is known, from the
// FArray::Remove call its array destructor makes. Parent classes list the size the executable
// gives them, not their members.
#ifndef VERSUS_CORE_MEMBER_ARRAY_TYPES_H
#define VERSUS_CORE_MEMBER_ARRAY_TYPES_H

#include "../build.h"
#include "../object/object_unmerged.h"
#include "../math/core_math.h"
#include "../static_mesh/static_mesh_arrays.h"

struct FElement_2 { BYTE unk_0[0x2]; };
struct FElement_4 { BYTE unk_0[0x4]; };
struct FElement_8 { BYTE unk_0[0x8]; };
struct FElement_c { BYTE unk_0[0xc]; };
struct FElement_10 { BYTE unk_0[0x10]; };
struct FElement_14 { BYTE unk_0[0x14]; };
struct FElement_18 { BYTE unk_0[0x18]; };
struct FElement_20 { BYTE unk_0[0x20]; };
struct FElement_28 { BYTE unk_0[0x28]; };
struct FElement_30 { BYTE unk_0[0x30]; };
struct FElement_3c { BYTE unk_0[0x3c]; };
struct FElement_44 { BYTE unk_0[0x44]; };
struct FElement_90 { BYTE unk_0[0x90]; };


class FString : public TArray<TCHAR> {
public:
    ~FString();                             // RVA 0x48b0
};

class UPrimitive : public UObject {
public:
    virtual ~UPrimitive();
    BYTE unk_28[0x54 - 0x28];
};

class UMesh : public UPrimitive {
public:
    virtual ~UMesh();
    BYTE unk_54[0x5c - 0x54];
};

class ULodMesh : public UMesh {
public:
    virtual ~ULodMesh();

    TArray<FElement_4> unk_5c;
    TArray<FElement_4> unk_68;
    BYTE unk_74[0x98 - 0x74];
    TArray<_WORD> unk_98;
    TArray<FElement_8> unk_a4;
    TArray<_WORD> unk_b0;
    TArray<FElement_c> unk_bc;
    TArray<FElement_8> unk_c8;
    BYTE unk_d4[0xf4 - 0xd4];
};

class ULodMeshInstance : public UObject {
public:
    virtual ~ULodMeshInstance();
    BYTE unk_28[0x78 - 0x28];
};

#endif
