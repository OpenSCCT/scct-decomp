// versus_actor_light_list_link.cpp -- link context for versus_actor_light_list.cpp. The bodies are
// copies of committed units under the class names of versus_actor_render_layout.h: the link gives
// each callee its retail register convention that way. Nothing here is counted.
#include "versus_actor_render_layout.h"

extern "C" __declspec(dllimport) double __cdecl floor(double);
enum { HASH_COUNT = 16384 };
enum { LE_StaticSpot = 8, LE_Spotlight = 12 };
template <class T> inline T Align(const T Ptr, INT Alignment)
{
    return (T)(((DWORD)Ptr + Alignment - 1) & ~(Alignment - 1));
}
inline DWORD GHash(DWORD Val) { return (Val ^ (Val >> 12) ^ (Val >> 24)) & (HASH_COUNT - 1); }

// 0xff220 (versus_vd5_item_0286.cpp)
BYTE *FMemCache::Get(QWORD Id, FCacheItem *&Item, INT Alignment)
{
    if (Id == MruId) {
        Item = MruItem;
        MruItem->Cost += COST_INFINITE;
        return Align(MruItem->Data, Alignment);
    }
    for (FCacheItem *HashItem = HashItems[GHash((DWORD)Id)]; HashItem;
         HashItem = HashItem->HashNext) {
        if (HashItem->Id == Id) {
            MruId = Id;
            MruItem = HashItem;
            Item = HashItem;
            HashItem->Time = Time;
            HashItem->Cost += COST_INFINITE;
            return Align(HashItem->Data, Alignment);
        }
    }
    return 0;
}

inline INT appRound(FLOAT F) { return (INT)floor(F + 0.5f); }

// 0x140e00 (versus_vd8_item_0071.cpp)
__declspec(noinline) FVector FVector::SafeNormal()
{
    FLOAT SquareSum = X * X + Y * Y + Z * Z;
    if (SquareSum >= 1.e-8f) {
        FLOAT Scale = 1.0f / appSqrt(SquareSum);
        X *= Scale;
        Y *= Scale;
        Z *= Scale;
        return *this;
    }
    return *GMath_Zero;
}

// 0x136290 (versus_vd7_item_0063.cpp)
void ComputeLightSortKey(FDynamicLight *Light, FDynamicActor *DynamicActor, FSphere BoundingSphere)
{
    AActor *Actor = Light->Actor;
    if (Actor->LightEffect == LE_Sunlight) {
        Light->SortKey = 0x7ffffffe;
        return;
    }
    if (Actor->LightEffect == LE_Spotlight || Actor->LightEffect == LE_StaticSpot) {
        FLOAT Dot = (BoundingSphere - Light->Position).SafeNormal() | Light->Direction;
        if (!(Dot > 0.0f && Dot > Square(1.0f - Actor->LightCone / 256.0f))) {
            Light->SortKey = 0;
            return;
        }
    }
    Light->SortKey = appRound(
        (1.0f -
            (Light->Position - BoundingSphere).SizeSquared() /
                Square(BoundingSphere.W + Light->Radius))
        * Actor->LightBrightness * 1024.0f);
}

void Escape(void *);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};
extern FMalloc *GMalloc;
extern const TCHAR MemChunk_Tag[];

// 0x577c0 (versus_scene_render_memory.cpp)
__declspec(noinline) BYTE *FMemStack::AllocateNewChunk(INT MinSize)
{
    FTaggedMemory *Chunk = 0;
    for (FTaggedMemory **Link = &UnusedChunks; *Link; Link = &(*Link)->Next) {
        if ((*Link)->DataSize >= MinSize) {
            Chunk = *Link;
            *Link = (*Link)->Next;
            break;
        }
    }
    if (!Chunk) {
        INT DataSize = Max(MinSize, DefaultChunkSize - (INT)sizeof(FTaggedMemory));
        Chunk = (FTaggedMemory *)GMalloc->Malloc(DataSize + sizeof(FTaggedMemory), MemChunk_Tag);
        Chunk->DataSize = DataSize;
    }
    Chunk->Next = TopChunk;
    TopChunk = Chunk;
    Top = Chunk->Data;
    End = Top + Chunk->DataSize;
    return Top;
}

struct FGlobalMath { BYTE unk[0x30]; void SinCos(INT Angle, FLOAT *OutSin, FLOAT *OutCos); };
extern FGlobalMath GMath;

// 0x9e5b0 (versus_actor_transforms.cpp)
FMatrix &AActor::LocalToWorld(FMatrix &Result) const
{
    FLOAT SR, SP, SY;
    FLOAT CR, CP, CY;
    GMath.SinCos(Rotation.Yaw, &SY, &CY);
    GMath.SinCos(Rotation.Pitch, &SP, &CP);
    GMath.SinCos(Rotation.Roll, &SR, &CR);
    FLOAT LX = Location.X, LY = Location.Y, LZ = Location.Z;
    FLOAT PX = PrePivot.X, PY = PrePivot.Y, PZ = PrePivot.Z;
    FLOAT DX = DrawScale3D.X * DrawScale;
    FLOAT DY = DrawScale3D.Y * DrawScale;
    FLOAT DZ = DrawScale3D.Z * DrawScale;
    FLOAT CPSY = CP * SY, CPCY = CP * CY;
    Result.M[0][0] = CPCY * DX;
    Result.M[0][1] = CPSY * DX;
    Result.M[0][2] = SP * DX;
    Result.M[0][3] = 0.f;
    FLOAT SRSP = SR * SP, SRSPSY = SRSP * SY, CRSY = CR * SY, CRCY = CR * CY, SRCP = SR * CP,
           SRCY = SR * CY, SRCYSP = SRCY * SP;
    Result.M[1][0] = (SRCYSP - CRSY) * DY;
    Result.M[1][1] = (CRCY + SRSPSY) * DY;
    Result.M[1][2] = -(SRCP * DY);
    Result.M[1][3] = 0.f;
    FLOAT SRSY = SR * SY, CRCYSP = CRCY * SP, CRSYSP = CRSY * SP, CRCP = CR * CP;
    Result.M[2][0] = -(CRCYSP + SRSY) * DZ;
    Result.M[2][1] = (SRCY - CRSYSP) * DZ;
    Result.M[2][2] = CRCP * DZ;
    Result.M[2][3] = 0.f;
    Result.M[3][3] = 1.f;
    FLOAT TX = DX * PX, TY = DY * PY, TZ = DZ * PZ;
    Result.M[3][0] = LX - TX * CPCY + (CRSY - SRCYSP) * TY + (CRCYSP + SRSY) * TZ;
    Result.M[3][1] = LY - ((SRCY - CRSYSP) * TZ + (CRCY + SRSPSY) * TY + TX * CPSY);
    Result.M[3][2] = LZ - (TX * SP - TY * SRCP + TZ * CRCP);
    return Result;
}

// 0x117db0 (versus_vd5_item_0370.cpp)
inline FLOAT FloatMax(FLOAT A, FLOAT B) { return *(DWORD *)&A >= *(DWORD *)&B ? A : B; }
FSphere FSphere::TransformBy(const FMatrix &M) const
{
    FSphere Result;
    (FVector &)Result = M.TransformFVector4(FVector4(X, Y, Z, 1.0f));
    FVector XAxis(M.M[0][0], M.M[0][1], M.M[0][2]);
    FVector YAxis(M.M[1][0], M.M[1][1], M.M[1][2]);
    FVector ZAxis(M.M[2][0], M.M[2][1], M.M[2][2]);
    Result.W = appSqrt(FloatMax(XAxis | XAxis, FloatMax(YAxis | YAxis, ZAxis | ZAxis))) * W;
    return Result;
}
