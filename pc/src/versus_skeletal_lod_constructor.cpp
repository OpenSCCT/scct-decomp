// versus_skeletal_lod_constructor.cpp -- the constructor of a skeletal mesh's level of detail
//
// FElement_<size> and the members named after offsets are not identified. The four lazy arrays
// have vtables at 0x10c09f88, 0x10c09f90, 0x10c09f80 and 0x10c09f98.
#include "versus_primitive_construction.h"

class FArchive;

#pragma pack(push, 4)

class FRawIndexBuffer {
public:
    FRawIndexBuffer();                                      // 0x1126e0
    virtual void VirtualSlot0();

    TArray<_WORD> Indices;
    unsigned __int64 CacheId;
    INT Revision;
};

class FVertexStream_c0a020 {
public:
    FVertexStream_c0a020();                                 // 0xa5140
    virtual void VirtualSlot0();

    INT unk_4;
    INT unk_8;
    unsigned __int64 CacheId;
    INT Revision;
    INT unk_18;
    INT unk_1c;
    TArray<FElement_20> Vertices;
};

// The part of a lazy array that remembers where its data is in the package file.
class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;
    FArchive *SavedAr;
    INT SavedPos;
};

template<class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();
    virtual void Load();
    virtual void Unload();
};

struct FStaticLODModel {
    FStaticLODModel();
    ~FStaticLODModel();                                     // 0xa60a0

    TArray<DWORD> unk_0;
    TArray<FElement_10> unk_c;
    INT unk_18;
    TArray<FElement_14> unk_1c;
    TArray<FElement_14> unk_28;
    FRawIndexBuffer unk_34;
    FRawIndexBuffer unk_50;
    FVertexStream_c0a020 unk_6c;
    TLazyArray<FElement_8> unk_98;
    TLazyArray<FElement_c> unk_b0;
    TLazyArray<FElement_a> unk_c8;
    TLazyArray<FVector> unk_e0;
    INT unk_f8[6];
};

#pragma pack(pop)

// 0xc21f0
FStaticLODModel::FStaticLODModel() {}

// Scaffolding for the link, not part of the unit.
void Driver_LodModel(void **Storage)
{
    new ((EInternal *)Storage[0]) FStaticLODModel;
    new ((EInternal *)Storage[1]) FStaticLODModel;
}
