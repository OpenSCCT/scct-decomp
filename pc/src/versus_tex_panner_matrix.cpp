// versus_tex_panner_matrix.cpp -- UTexPanner's texture matrix

typedef int INT;
typedef float FLOAT;
typedef unsigned char BYTE;

extern "C" __declspec(dllimport) double floor(double);

inline INT appTrunc(FLOAT F) { return (INT)F; }
inline INT appFloor(FLOAT F) { return appTrunc((FLOAT)floor(F)); }

struct FVector
{
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector operator*(FLOAT Scale) const { return FVector(X * Scale, Y * Scale, Z * Scale); }
};
struct FRotator
{
    INT Pitch, Yaw, Roll;
    FVector Vector() const;
};

struct FPlane
{
    FLOAT X, Y, Z, W;
    FPlane() {}
    FPlane(FLOAT InX, FLOAT InY, FLOAT InZ, FLOAT InW) { X = InX; Y = InY; Z = InZ; W = InW; }
};

struct FMatrix
{
    FPlane XPlane, YPlane, ZPlane, WPlane;
    FMatrix() {}
    FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW);
};

// The constructor at 0x4fbc0, copied so LTCG gives it its retail convention.
__declspec(noinline) FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ,
                                      const FPlane &InW)
    : XPlane(InX), YPlane(InY), ZPlane(InZ), WPlane(InW)
{
}

struct FCoords
{
    FVector Origin, XAxis, YAxis, ZAxis;
    FCoords operator/(const FRotator &Rot) const;   // RVA 0x411a0
};

// The coordinate system passed to FCoords::operator/ lives at 0x10ccac00,
// the start of GMath in this build.
struct FGlobalMath
{
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

inline FVector FRotator::Vector() const { return (GMath.UnitCoords / *this).XAxis; }

class UMaterial
{
public:
    // Slots 0-25 are not needed here.
    virtual void VSlot00(); virtual void VSlot01(); virtual void VSlot02(); virtual void VSlot03();
    virtual void VSlot04(); virtual void VSlot05(); virtual void VSlot06(); virtual void VSlot07();
    virtual void VSlot08(); virtual void VSlot09(); virtual void VSlot10(); virtual void VSlot11();
    virtual void VSlot12(); virtual void VSlot13(); virtual void VSlot14(); virtual void VSlot15();
    virtual void VSlot16(); virtual void VSlot17(); virtual void VSlot18(); virtual void VSlot19();
    virtual void VSlot20(); virtual void VSlot21(); virtual void VSlot22(); virtual void VSlot23();
    virtual void VSlot24(); virtual void VSlot25();
    virtual INT MaterialUSize();   // slot 26 (+0x68)
    virtual INT MaterialVSize();   // slot 27 (+0x6c)
    BYTE Pad_04[0x54];
};

class UTexModifier : public UMaterial
{
public:
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
};

// UTexPanner: PanDirection +0x58, PanRate +0x64, M +0x68.
class UTexPanner : public UTexModifier
{
public:
    FRotator PanDirection;
    FLOAT PanRate;
    FMatrix M;
    virtual FMatrix *GetMatrix(FLOAT TimeSeconds);
};

// UTexPanner::GetMatrix: the panned distance, kept between 0 and 1 on each axis.
FMatrix *UTexPanner::GetMatrix(FLOAT TimeSeconds)
{
    FVector D = PanDirection.Vector();
    FLOAT Rate = TimeSeconds * PanRate;
    FLOAT du = D.X * Rate;
    FLOAT dv = D.Y * Rate;
    du -= appFloor(du);
    dv -= appFloor(dv);
    M = FMatrix(FPlane(1, 0, 0, 0), FPlane(0, 1, 0, 0), FPlane(du, dv, 1, 0), FPlane(0, 0, 0, 1));
    return &M;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_GetMatrix(UTexPanner *P, FLOAT T) { Escape(&GMath); P->UTexPanner::GetMatrix(T); }
