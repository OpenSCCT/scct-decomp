// Work item 0071: Versus RVA 0x140910-0x140e74.
// Engine/Core inline helpers (VC7.0 /GL + /LTCG):
// - 0x140910: New<DWORD>(FMemStack&, INT, INT)
// - 0x140950: NewZeroed<DWORD>(FMemStack&, INT, INT)
// - 0x1409c0: FConvexVolume::Set(const FMatrix&) (neutral method name)
// - 0x140d40: FPerspectiveMatrix::FPerspectiveMatrix(FLOAT, FLOAT, FLOAT, FLOAT, FLOAT)
// - 0x140e00: FVector::SafeNormalInPlace() (neutral method name)

#define VERSUS_MATRIX_PLANES_CALLED   // retail calls the copy out of line
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_malloc.h"
#include "versus_core_memory.h"
#include "versus_core_math.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl tan(double);
extern "C" void * __cdecl memset(void *Dest, int Val, unsigned int Count);
#pragma intrinsic(sqrt, tan, memset)

inline FLOAT appTan(FLOAT A) { return (FLOAT)tan(A); }
inline void appMemzero(void *Dest, INT Count) { memset(Dest, 0, Count); }

template <class T> inline T Min(const T A, const T B) { return (A <= B) ? A : B; }
template <class T> inline T Max(const T A, const T B) { return (A >= B) ? A : B; }

// ---- FMemStack (from pc/src/versus_vd3_item_0234.cpp) ----

inline void *appMalloc(INT Size, const TCHAR *Tag) { return GMalloc->Malloc(Size, Tag); }

// Retail 0x577c0, reproduced so LTCG uses its custom calling convention (edi=this, eax=MinSize).
BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &UnusedChunks; *Link; Link = &(*Link)->Next)
    {
        if ((*Link)->DataSize >= MinSize)
        {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk)
    {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)appMalloc(DataSize + sizeof(FTaggedMemory), L"MemChunk");
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

// 0x140910: New<T>(FMemStack&, INT, INT) for 4-byte element type (LTCG: eax=&Mem, ebx=Align, stack=Count).
template <class T>
__declspec(noinline) T *New(FMemStack &Mem, INT Count, INT Align)
{
    return (T *)Mem.PushBytes(Count * sizeof(T), Align);
}

// 0x140950: NewZeroed<T>(FMemStack&, INT, INT) for 4-byte element type (LTCG: eax=&Mem, ecx=Count, stack=Align).
// Near miss: retail inlines UE2's inline-asm appMemzero (UnVcWin32.h); kept as C memset under no-asm rule.
template <class T>
__declspec(noinline) T *NewZeroed(FMemStack &Mem, INT Count, INT Align)
{
    BYTE *Result = Mem.PushBytes(Count * sizeof(T), Align);
    appMemzero(Result, Count * sizeof(T));
    return (T *)Result;
}

// ---- Core Math (from pc/src/versus_vd3_item_0206.cpp and versus_vd4_item_0202.cpp) ----

__declspec(dllimport) extern const FVector GBoxStartMin;

inline FLOAT FDistSquared(const FVector &V1, const FVector &V2)
{
    return (V1 - V2).SizeSquared();
}

FBox &FBox::operator+=(const FVector &Other)
{
    if (Min.X - Max.X != 1.f)
    {
        Min.X = ::Min(Min.X, Other.X); Min.Y = ::Min(Min.Y, Other.Y); Min.Z = ::Min(Min.Z, Other.Z);
        Max.X = ::Max(Max.X, Other.X); Max.Y = ::Max(Max.Y, Other.Y); Max.Z = ::Max(Max.Z, Other.Z);
    }
    else
    {
        Min = Max = Other;
    }
    return *this;
}

FBox::FBox(const FVector *Points, INT Count)
    : Min(GBoxStartMin), Max(GMath_Zero)
{
    for (INT i = 0; i < Count; i++)
        *this += Points[i];
}

// Retail 0x50ac0, reproduced so LTCG uses its custom calling convention (edi=this, eax=Count, stack=Pts).
FSphere::FSphere(const FVector *Pts, INT Count)
    : FPlane(0, 0, 0, 0)
{
    if (Count)
    {
        FBox Box(Pts, Count);
        *this = FSphere(Box.GetCenter(), 0);
        for (INT i = 0; i < Count; i++)
        {
            FLOAT Dist = FDistSquared(*this, Pts[i]);
            if (Dist > W)
                W = Dist;
        }
        W = (FLOAT)sqrt(W) * 1.001f;
    }
}

// Retail 0x4fbc0, reproduced so LTCG uses its custom calling convention (eax=this, edx=InZ, ecx=InW, stack=InX,InY).
FMatrix::FMatrix(const FPlane &InX, const FPlane &InY, const FPlane &InZ, const FPlane &InW)
{
    M[0][0] = InX.X; M[0][1] = InX.Y; M[0][2] = InX.Z; M[0][3] = InX.W;
    M[1][0] = InY.X; M[1][1] = InY.Y; M[1][2] = InY.Z; M[1][3] = InY.W;
    M[2][0] = InZ.X; M[2][1] = InZ.Y; M[2][2] = InZ.Z; M[2][3] = InZ.W;
    M[3][0] = InW.X; M[3][1] = InW.Y; M[3][2] = InW.Z; M[3][3] = InW.W;
}

// Retail 0x53af0 stub body so LTCG uses its custom calling convention (eax=this, ebx=hidden return).
FMatrix FMatrix::Inverse() const
{
    FMatrix Result;
    FLOAT Det = Determinant();
    if (Det == 0.0f)
        return Identity;
    FLOAT RDet = 1.0f / Det;
    Result.M[0][0] = RDet * (M[3][3] * M[2][2] - M[2][3] * M[3][2]);
    return Result;
}

// ---- 0x140e00: FVector::SafeNormalInPlace (neutral method name) ----

FVector FVector::SafeNormalInPlace()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f)
    {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return GMath_Zero;
}

// ---- Scaffolding for the LTCG link, not part of the unit ----

void Escape(void *);
void UseMatrix(const FMatrix &M);
inline void *operator new(unsigned int, void *Mem) { return Mem; }

DWORD *Driver_140910(FMemStack *Mem, INT Count, INT Align)
{
    Escape(&GMalloc);
    Escape(&FMemStack::UnusedChunks);
    DWORD *A = New<DWORD>(*Mem, Count, Align);
    DWORD *B = New<DWORD>(*Mem, Count + 1, Align);
    Escape(A);
    return B;
}

DWORD *Driver_140950(FMemStack *Mem, INT Count, INT Align)
{
    Escape(&GMalloc);
    Escape(&FMemStack::UnusedChunks);
    DWORD *A = NewZeroed<DWORD>(*Mem, Count, Align);
    DWORD *B = NewZeroed<DWORD>(*Mem, Count + 1, Align);
    Escape(A);
    return B;
}

void Driver_140e00(FVector *V, FVector *Out)
{
    Out[0] = V[0].SafeNormalInPlace();
    Out[1] = V[1].SafeNormalInPlace();
}
