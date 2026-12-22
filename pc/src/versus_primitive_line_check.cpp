// versus_primitive_line_check.cpp -- a line against an actor's collision cylinder
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;

extern "C" double __cdecl sqrt(double);
#pragma intrinsic(sqrt)
inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }

template<class T> inline T Square(const T A) { return A * A; }
template<class T> T Min(const T A, const T B);              // 0xc880
template<class T> T Max(const T A, const T B);              // 0xc860
template<class T> T Clamp(const T X, const T Low, const T High); // 0x4f040

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator+(const FVector &V) const;              // 0x405a0
    FVector operator-(const FVector &V) const;              // 0x405d0
    FVector operator*(FLOAT Scale) const;                   // 0x40600
    FVector operator*(const FVector &V) const { return FVector(X * V.X, Y * V.Y, Z * V.Z); }
    FLOAT operator|(const FVector &V) const { return X * V.X + Y * V.Y + Z * V.Z; }
    UBOOL Normalize();                                      // 0x4f7a0
    FVector SafeNormal() const;                             // 0x50d30
};

__declspec(dllimport) extern const FVector GMath_UnitZ;     // (0, 0, 1)
__declspec(dllimport) extern const FVector GDownVector;     // (0, 0, -1)

class UMaterial;
class UPrimitive;

template<class T> class TArray {
public:
    T &operator()(INT i) { return Data[i]; }
    INT Num() const { return ArrayNum; }

private:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
};

class AActor {
public:
    unsigned char unk_0[0x80];
    FVector Location;                                       // 0x80
    unsigned char unk_8c[0x240 - 0x8c];
    TArray<UMaterial *> Skins;                              // 0x240
    unsigned char unk_24c[0x268 - 0x24c];
    FLOAT CollisionRadius;                                  // 0x268
    FLOAT CollisionHeight;                                  // 0x26c
};

struct FCheckResult {
    FCheckResult *Next;
    AActor *Actor;
    FVector Location;
    FVector Normal;
    UPrimitive *Primitive;
    FLOAT Time;
    INT Item;
    UMaterial *Material;
};

class UPrimitive {
public:
    virtual UBOOL LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags);
};

// UPrimitive::LineCheck
UBOOL UPrimitive::LineCheck(FCheckResult &Result, AActor *Owner, const FVector &End,
                            const FVector &Start, const FVector &Extent, DWORD ExtraNodeFlags,
                            DWORD TraceFlags)
{
    Result.Time = 1.f;
    if (!Owner)
        return 1;

    FVector Cylinder(Owner->CollisionRadius, Owner->CollisionRadius, Owner->CollisionHeight);
    FVector NetExtent(Extent.X + Cylinder.X, Extent.Y + Cylinder.Y, Extent.Z + Cylinder.Z);

    // Both ends beyond the same side of the cylinder's box.
    if (Start.X > Owner->Location.X + NetExtent.X && End.X > Owner->Location.X + NetExtent.X)
        return 1;
    if (Start.X < Owner->Location.X - NetExtent.X && End.X < Owner->Location.X - NetExtent.X)
        return 1;
    if (Start.Y > Owner->Location.Y + NetExtent.Y && End.Y > Owner->Location.Y + NetExtent.Y)
        return 1;
    if (Start.Y < Owner->Location.Y - NetExtent.Y && End.Y < Owner->Location.Y - NetExtent.Y)
        return 1;
    FLOAT TopZ = Owner->Location.Z + NetExtent.Z;
    if (Start.Z > TopZ && End.Z > TopZ)
        return 1;
    FLOAT BottomZ = Owner->Location.Z - NetExtent.Z;
    if (Start.Z < BottomZ && End.Z < BottomZ)
        return 1;

    // Clip the line to the top and bottom planes.
    FLOAT EnterTime = 0.f;
    FLOAT LeaveTime = 1.f;
    if (Start.Z > TopZ && End.Z < TopZ) {
        FLOAT Time = (TopZ - Start.Z) / (End.Z - Start.Z);
        if (Time > EnterTime) {
            EnterTime = Max(EnterTime, Time);
            Result.Normal = GMath_UnitZ;
        }
    } else if (Start.Z < TopZ && End.Z > TopZ) {
        LeaveTime = Min(LeaveTime, (TopZ - Start.Z) / (End.Z - Start.Z));
    }
    if (Start.Z < BottomZ && End.Z > BottomZ) {
        FLOAT Time = (BottomZ - Start.Z) / (End.Z - Start.Z);
        if (Time > EnterTime) {
            EnterTime = Max(EnterTime, Time);
            Result.Normal = GDownVector;
        }
    } else if (Start.Z > BottomZ && End.Z < BottomZ) {
        LeaveTime = Min(LeaveTime, (BottomZ - Start.Z) / (End.Z - Start.Z));
    }
    if (EnterTime >= LeaveTime)
        return 1;

    // The line against the endless cylinder, as a quadratic in the time.
    FLOAT StartX = Start.X - Owner->Location.X;
    FLOAT StartY = Start.Y - Owner->Location.Y;
    FLOAT DeltaX = End.X - Start.X;
    FLOAT DeltaY = End.Y - Start.Y;
    FLOAT A = DeltaX * DeltaX + DeltaY * DeltaY;
    FLOAT B = 2.f * (StartX * DeltaX + StartY * DeltaY);
    FLOAT C = StartX * StartX + StartY * StartY - Square(NetExtent.X);
    FLOAT Discriminant = B * B - 4.f * A * C;

    // Already inside: blocked only when it moves further in.
    if (C < 1.f && Start.Z > BottomZ && Start.Z < TopZ) {
        if ((((End - Start) * FVector(1, 1, 0)) | (Start - Owner->Location)) < -0.1f) {
            Result.Time = 0.f;
            Result.Location = Start;
            Result.Normal = ((Start - Owner->Location) * FVector(1, 1, 0)).SafeNormal();
            Result.Actor = Owner;
            Result.Primitive = 0;
            if (Owner->Skins.Num())
                Result.Material = Owner->Skins(0);
            else
                Result.Material = 0;
            return 0;
        }
        return 1;
    }

    if (Discriminant < 0.f)
        return 1;
    if (A < Square(0.0001f)) {
        if (C > 0.f)
            return 1;
    } else {
        Discriminant = appSqrt(Discriminant);
        FLOAT Scale = 0.5 / A;
        LeaveTime = Min(LeaveTime, (Discriminant - B) * Scale);
        FLOAT Time = -(Discriminant + B) * Scale;
        if (Time > EnterTime) {
            EnterTime = Time;
            Result.Normal = Start + (End - Start) * EnterTime - Owner->Location;
            Result.Normal.Z = 0.f;
            Result.Normal.Normalize();
        }
        if (EnterTime >= LeaveTime)
            return 1;
    }
    Result.Time = Clamp(EnterTime - 0.001f, 0.f, 1.f);
    Result.Location = Start + (End - Start) * Result.Time;
    Result.Actor = Owner;
    Result.Primitive = 0;
    return 0;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_LineCheck(void *Mem) { Escape(new(Mem) UPrimitive); }
