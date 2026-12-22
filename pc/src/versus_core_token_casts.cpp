// versus_core_token_casts.cpp -- vector and rotator casts, and the new operator, of the script
// interpreter
#include "versus_core_token_natives.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl atan2(double, double);
#pragma intrinsic(sqrt, atan2)

inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
inline FLOAT appAtan2(FLOAT Y, FLOAT X) { return (FLOAT)atan2(Y, X); }

enum { INDEX_NONE = -1 };

#define PI (3.1415926535897932f)

struct FRotator;

struct FVector {
    FLOAT X, Y, Z;

    FVector() {}
    FVector(const FVector &V) : X(V.X), Y(V.Y), Z(V.Z) {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    UBOOL IsZero() const { return X == 0.f && Y == 0.f && Z == 0.f; }
    inline FRotator Rotation() const;
};

// Angles in units of 1/65536 of a turn.
struct FRotator {
    INT Pitch, Yaw, Roll;

    FRotator() {}
    FRotator(INT InPitch, INT InYaw, INT InRoll) : Pitch(InPitch), Yaw(InYaw), Roll(InRoll) {}
    UBOOL IsZero() const
    {
        return (Pitch & 65535) == 0 && (Yaw & 65535) == 0 && (Roll & 65535) == 0;
    }
    inline FVector Vector() const;
};

struct FCoords {
    FVector Origin;
    FVector XAxis;
    FVector YAxis;
    FVector ZAxis;

    FCoords operator/(const FRotator &Rot) const;
};

struct FGlobalMath {
    FCoords UnitCoords;
};
extern FGlobalMath GMath;

inline FRotator FVector::Rotation() const
{
    FRotator R;
    R.Yaw = (INT)(appAtan2(Y, X) * (65535.f / (2.f * PI)));
    R.Pitch = (INT)(appAtan2(Z, appSqrt(X * X + Y * Y)) * (65535.f / (2.f * PI)));
    R.Roll = 0;
    return R;
}

inline FVector FRotator::Vector() const { return (GMath.UnitCoords / *this).XAxis; }

#define P_GET_VECTOR(Var) FVector Var(0.f, 0.f, 0.f); Stack.Step(Stack.Object, &Var)
#define P_GET_ROTATOR(Var) FRotator Var(0, 0, 0); Stack.Step(Stack.Object, &Var)

// UObject::execVectorToBool
void UObject::execVectorToBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(V);
    *(UBOOL *)Result = V.IsZero() ? 0 : 1;
}

// UObject::execVectorToRotator
void UObject::execVectorToRotator(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(V);
    *(FRotator *)Result = V.Rotation();
}

// UObject::execRotatorToBool
void UObject::execRotatorToBool(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(R);
    *(UBOOL *)Result = R.IsZero() ? 0 : 1;
}

// UObject::execRotatorToVector
void UObject::execRotatorToVector(FFrame &Stack, RESULT_DECL)
{
    P_GET_ROTATOR(R);
    *(FVector *)Result = R.Vector();
}

enum { NEW_ALLOWED_FLAGS = 0x00784085 };    // object flags a script may ask for; name invented

inline UObject *StaticConstructObject(UClass *Type, UObject *Outer, FName Name, DWORD Flags,
                                      UObject *Template, FOutputDevice *Error,
                                      UObject *SubobjectRoot = 0)
{
    UObject *Object = UObject::StaticAllocateObject(Type, Outer, Name, Flags, Template, Error, 0,
                                                    SubobjectRoot);
    if (Object)
        Type->ClassConstructor(Object);
    return Object;
}

// UObject::execNew
void UObject::execNew(FFrame &Stack, RESULT_DECL)
{
    P_GET_OBJECT_OPTX(UObject, Outer, (GetIndex() != INDEX_NONE ? this : 0));
    P_GET_NAME(Name);
    P_GET_INT(Flags);
    P_GET_OBJECT(UClass, Type);

    if (Flags & ~NEW_ALLOWED_FLAGS)
        Stack.Logf(L"new: Flags %08X not allowed", Flags & ~NEW_ALLOWED_FLAGS);
    if (!Outer)
        Outer = GObjTransientPkg;
    *(UObject **)Result = StaticConstructObject(Type, Outer, Name, Flags & NEW_ALLOWED_FLAGS, 0,
                                                &Stack);
}

// Scaffolding for the link, not part of the unit.
void Driver_token_casts(Native *Out)
{
    Escape(GNatives);
    *Out++ = &UObject::execVectorToBool;
    *Out++ = &UObject::execVectorToRotator;
    *Out++ = &UObject::execRotatorToBool;
    *Out++ = &UObject::execRotatorToVector;
    *Out++ = &UObject::execNew;
}
