// versus_model_constructor.cpp -- the UModel constructor
//
// The record and element types are not identified. Each is named after its size.
#include "versus_object_construction.h"

// Constants the engine reaches through pointers.
extern const FVector *GMath_UnitX;
extern const FVector *GMath_Zero;

// One corner of a primitive's bounds, copied component by component.
struct FBoundsCorner {
    FLOAT X, Y, Z;
    FBoundsCorner(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
};

// A primitive's bounding sphere: center and radius.
struct FBoundsSphere {
    FLOAT X, Y, Z, W;
    FBoundsSphere() : X(0.f), Y(0.f), Z(0.f), W(0.f) {}
};

class UPrimitive : public UObject {
public:
    UPrimitive() : BoundsMin(*GMath_UnitX), BoundsMax(*GMath_Zero) {}
    virtual ~UPrimitive();

    FBoundsCorner BoundsMin;
    FBoundsCorner BoundsMax;
    FBoundsSphere BoundsSphere;
};

struct FElement_2 { BYTE unk_0[0x2]; };
struct FElement_4 { BYTE unk_0[0x4]; };
struct FElement_c { BYTE unk_0[0xc]; };
struct FElement_10 { BYTE unk_0[0x10]; };
struct FElement_18 { BYTE unk_0[0x18]; };

// An array whose elements have destructors.
template<class T> class TModelArray : public FArray {
public:
    TModelArray() {}
    explicit TModelArray(INT InNum) : FArray(InNum, sizeof(T)) {}
    ~TModelArray();
};

template<class T> class TModelTransArray : public TModelArray<T> {
public:
    UObject *Owner;
    TModelTransArray(UObject *InOwner, INT InNum = 0) : TModelArray<T>(InNum), Owner(InOwner) {}
};

template<class T> class TModelSimpleArray : public FSimpleArray {
public:
    ~TModelSimpleArray();
};

struct FModelRecord_5c { BYTE unk_0[0x5c]; };
struct FModelRecord_2c { BYTE unk_0[0x2c]; };
struct FModelRecord_38 { BYTE unk_0[0x38]; };
struct FModelRecord_70 { BYTE unk_0[0x70]; };
struct FModelRecord_a4 { BYTE unk_0[0xa4]; };

class UPolys;

class UModel : public UPrimitive {
public:
    UModel();
    virtual ~UModel();
    static void InternalConstructor(void *Storage);
    void EmptyModel(INT EmptySurfInfo, INT EmptyPolys);

    UPolys *Polys;
    TModelTransArray<FModelRecord_5c> unk_54;
    TModelTransArray<FElement_2> unk_64;
    TModelTransArray<FElement_c> unk_74;
    TModelTransArray<FElement_c> unk_84;
    TModelTransArray<FModelRecord_2c> unk_94;
    TModelArray<FElement_18> unk_a4;
    TModelArray<FElement_4> unk_b0;
    TModelArray<FElement_4> unk_bc;
    TModelArray<FElement_4> unk_c8;
    TModelArray<FModelRecord_38> unk_d4;
    TModelArray<FModelRecord_70> unk_e0;
    TModelArray<FModelRecord_a4> unk_ec;
    TModelArray<FElement_4> unk_f8;
    INT unk_104;
    BYTE unk_108[0x8];
    INT unk_110;
    TModelSimpleArray<FElement_10> unk_114;
};

// UModel::UModel
UModel::UModel()
    : unk_54(this), unk_64(this), unk_74(this), unk_84(this), unk_94(this),
      unk_104(1)
{
    EmptyModel(1, 0);
}

// UModel::InternalConstructor
void UModel::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UModel;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_ModelConstructor(void *Storage)
{
    Escape(&GMath_UnitX);
    Escape(&GMath_Zero);
    UModel::InternalConstructor(Storage);
}
