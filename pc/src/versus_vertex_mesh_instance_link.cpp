// versus_vertex_mesh_instance_link.cpp -- the routines vertex mesh instances call, as link context
//
// Never a unit of its own. Each body follows the recorded unit at the address its comment gives.
#include "versus_vertex_mesh_instance.h"

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
inline FLOAT Clamp(FLOAT Value, FLOAT Low, FLOAT High)
{
    return Value < Low ? Low : Value < High ? Value : High;
}

// AActor::ReplicateAnim (0x8ecc0)
void AActor::ReplicateAnim(INT Channel, FName Sequence, FLOAT Rate, FLOAT Frame, FLOAT TweenRate,
                           FLOAT Last, UBOOL bLooping)
{
    if (bReplicateAnimations && Channel == 0) {
        FLOAT NewRate = Last == 0.f ? 124.f : (Clamp(Rate, -4.f, 4.f) + 4.f) * 31.f;
        if (SimAnim.AnimSequence != Sequence || (FLOAT)SimAnim.AnimRate != NewRate
            || SimAnim.bAnimLoop != bLooping)
            bNetDirty = 1;
        SimAnim.AnimSequence = Sequence;
        SimAnim.bAnimLoop = (SimAnim.bAnimLoop & ~1) | bLooping;
        SimAnim.AnimRate = (BYTE)NewRate;
        SimAnim.AnimFrame = (BYTE)((Clamp(Frame, -1.f, 1.f) + 1.f) * 127.f);
        SimAnim.TweenRate = (BYTE)(Clamp(TweenRate, 0.f, 63.f) * 4.f);
    }
}

// FBox::operator+= (0x86830) and operator+ (0x867c0)
FBox &FBox::operator+=(const FBox &Other)
{
    if (Min.X - Max.X != 1.f) {
        Min.X = ::Min(Min.X, Other.Min.X);
        Min.Y = ::Min(Min.Y, Other.Min.Y);
        Min.Z = ::Min(Min.Z, Other.Min.Z);
        Max.X = ::Max(Max.X, Other.Max.X);
        Max.Y = ::Max(Max.Y, Other.Max.Y);
        Max.Z = ::Max(Max.Z, Other.Max.Z);
    } else {
        *this = Other;
    }
    return *this;
}
FBox FBox::operator+(const FBox &Other) const
{
    return FBox(*this) += Other;
}
