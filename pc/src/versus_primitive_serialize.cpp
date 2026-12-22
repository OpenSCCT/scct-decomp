// versus_primitive_serialize.cpp -- UPrimitive::Serialize
//
// UPrimitive is named by its class registration (vtable 0x10c0a7d4). The box and sphere structures
// are named for what the two serializers read: two points with a flag, and a point with a radius.
inline void *operator new(unsigned int, void *Mem) { return Mem; }

typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef float FLOAT;

class UObject;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);
    virtual void SerializeBits(void *V, INT LengthBits);
    virtual void SerializeInt(DWORD &Value, DWORD Max);
    virtual void Preload(UObject *Object);
    virtual void CountBytes(DWORD InNum, DWORD InMax);
    virtual FArchive &operator<<(class FName &N);   // +0x1c: overloads go in backwards
    virtual FArchive &operator<<(UObject *&Object); // +0x18

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;                  // 0x10
    UBOOL ArIsSaving;
    UBOOL unk_18;
    UBOOL unk_1c;
};

struct FBox;
struct FSphere;
FArchive &operator<<(FArchive &Ar, FBox &Box);          // 0x860d0
FArchive &operator<<(FArchive &Ar, FSphere &Sphere);    // 0x86060

struct FBox {
    FLOAT Min[3];
    FLOAT Max[3];
};

struct FSphere {
    FLOAT X, Y, Z, W;
};

class UObject {
public:
    virtual void VirtualSlot0();
    virtual void Serialize(FArchive &Ar);

    BYTE unk_04[0x24];
};

class UPrimitive : public UObject {
public:
    virtual void Serialize(FArchive &Ar);

    FBox     BoundingBox;               // 0x28
    FSphere  BoundingSphere;            // 0x40
    UObject *unk_50;
};

// UPrimitive::Serialize
void UPrimitive::Serialize(FArchive &Ar)
{
    UObject::Serialize(Ar);
    Ar << BoundingBox << BoundingSphere;
    if (!Ar.unk_1c)
        Ar << unk_50;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);

void Driver_PrimitiveSerialize(void *Mem)
{
    Escape(new (Mem) UPrimitive);
}
