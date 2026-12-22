// versus_primitive_serialize_link.cpp -- the box and sphere serializers, as link context
//
// The link derives the registers a function takes its arguments in from its body.
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef unsigned char BYTE;
typedef float FLOAT;

class FArchive {
public:
    virtual ~FArchive();
    virtual void Serialize(void *V, INT Length);

    INT   ArVer;
    INT   ArNetVer;
    INT   ArLicenseeVer;
    UBOOL ArIsLoading;                  // 0x10

    INT Ver() const { return ArVer; }
    UBOOL IsLoading() const { return ArIsLoading; }
};

inline FArchive &operator<<(FArchive &Ar, FLOAT &F)
{
    Ar.Serialize(&F, sizeof(F));
    return Ar;
}

inline FArchive &operator<<(FArchive &Ar, BYTE &B)
{
    Ar.Serialize(&B, 1);
    return Ar;
}

struct FBox {
    FLOAT Min[3];
    FLOAT Max[3];
};

struct FSphere {
    FLOAT X, Y, Z, W;
};

// 0x86060
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FSphere &Sphere)
{
    if (Ar.Ver() <= 61)
        return Ar << Sphere.X << Sphere.Y << Sphere.Z;
    else
        return Ar << Sphere.X << Sphere.Y << Sphere.Z << Sphere.W;
}

// 0x860d0
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FBox &Box)
{
    BYTE IsValid = (Box.Min[0] - Box.Max[0] != 1.f);
    Ar << Box.Min[0] << Box.Min[1] << Box.Min[2] << Box.Max[0] << Box.Max[1] << Box.Max[2] << IsValid;
    if (Ar.IsLoading() && !IsValid) {
        Box.Max[0] = 0.f;
        Box.Min[0] = 1.f;
    }
    return Ar;
}
