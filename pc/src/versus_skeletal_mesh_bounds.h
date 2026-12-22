// versus_skeletal_mesh_bounds.h -- skeletal meshes as the bounds builder (Versus 0x1456d0) uses them
//
// The layout is the one of versus_vertex_mesh.h, read from the retail code of the mesh classes. The
// box has the accessors that the shipped editor's build of the same function shows; their names are
// invented.
#ifndef VERSUS_SKELETAL_MESH_BOUNDS_H
#define VERSUS_SKELETAL_MESH_BOUNDS_H

typedef int INT;
typedef unsigned long DWORD;
typedef float FLOAT;
typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef unsigned int size_t;

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;

class FArray {
public:
    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FArray()
    {
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
        }
        ArrayNum = ArrayMax = 0;
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
    void Empty(INT ElementSize, INT Slack);

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray() {}
    ~TArray() { FArray::Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT i) { return ((T *)Data)[i]; }
    INT Add(INT Count = 1) { return FArray::Add(Count, sizeof(T)); }
    INT AddItem(const T &Item)
    {
        INT Index = Add();
        (*this)(Index) = Item;
        return Index;
    }
};

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator+(const FVector &V) const { return FVector(X + V.X, Y + V.Y, Z + V.Z); }
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};
extern const FVector &GMath_Zero;
extern const FVector &GMath_UnitX;

struct FPlane : public FVector {
    FLOAT W;
};

// A box is empty while Min.X - Max.X is one.
struct FBox {
    FVector Min;
    FVector Max;

    FBox(const FVector *Points, INT Count);                 // 0x50ce0
    FBox(const FVector &InMin, const FVector &InMax) : Min(InMin), Max(InMax)
    {
        Init();
        *this += InMin;
        *this += InMax;
    }
    void Init()
    {
        Min = GMath_UnitX;
        Max = GMath_Zero;
    }
    FVector GetCenter() const { return FVector((Min + Max) * 0.5f); }
    const FVector &GetMin() const { return Min; }
    const FVector &GetMax() const { return Max; }
    FBox &operator+=(const FVector &Other);                 // 0x4f820
};

struct FSphere : public FPlane {
    FSphere(const FVector *Points, INT Count);              // 0x50ac0
};

class UObject {
public:
    virtual ~UObject();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void VirtualSlot7();
    virtual void VirtualSlot8();
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual void VirtualSlot13();
    virtual void VirtualSlot14();
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void VirtualSlot19();
    virtual void VirtualSlot20();
    virtual void VirtualSlot21();

    BYTE unk_4[0x28 - 0x4];
};

class UPrimitive : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();

    FBox BoundingBox;                                       // 0x28
    FSphere BoundingSphere;                                 // 0x40
};

class AActor;

class UMesh : public UPrimitive {
public:
    BYTE unk_50[0xf4 - 0x50];
};

class FLazyLoader {
public:
    virtual void Load();

    DWORD unk_4, unk_8;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
};

class USkeletalMesh : public UMesh {
public:
    TLazyArray<FVector> Points;                             // 0xf4
};

class UMeshInstance : public UPrimitive {
public:
    virtual AActor *GetActor();
    virtual void VirtualSlot31();
    virtual UMesh *GetMesh();
};

class USkeletalMeshInstance : public UMeshInstance {
public:
    void MeshBuildBounds();
};

class FOutputDevice {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void __cdecl StatusUpdatef(INT Numerator, INT Denominator, const TCHAR *Format, ...);
};
extern FOutputDevice *GWarn;

#pragma pack(pop)

#endif
