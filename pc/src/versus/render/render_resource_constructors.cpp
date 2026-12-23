// Work item 0366: Versus RVA 0xa2eb0-0xa2f94.
// 0xa2eb0: UERainPrimitive destructor (its deleting destructor is at 0xa2e80).
// 0xa2f40: constructor of a render resource (LTCG, this in ESI); class name not
// recovered, so it is called FRenderResource_A2F40.
#include "../build.h"
#include "../../unreal_containers.h"
#include "../object/cache_ids.h"
#include "../object/object.h"
#include "../object/object_destroy.h"
typedef unsigned __int64 QWORD;

enum { INDEX_NONE = -1 };

class UPrimitive : public UObject {
public:
    virtual ~UPrimitive();
    BYTE unk_28[0x58 - 0x28];
};

// Member at 0x58: its out-of-line cleanup (0xaedf20) takes the member by pointer.
struct FRainMember58;
void __stdcall DestroyRainMember58(FRainMember58 *Member);
struct FRainMember58 {
    DWORD Data[7];
    ~FRainMember58() { DestroyRainMember58(this); }
};

// Member at 0x74 with an out-of-line destructor (0x90c4e0).
struct FRainMember74 {
    DWORD Data[3];
    ~FRainMember74();
};

class UERainPrimitive : public UPrimitive {
public:
    virtual ~UERainPrimitive();
    FRainMember58 Member58;
    FRainMember74 Member74;
};

UERainPrimitive::~UERainPrimitive() { ConditionalDestroy(); }

// ---------------------------------------------------------------------------
// 0xa2f40: render-resource constructor. The cache id is the global counter
// shifted into the high bits plus the resource type 0xE1 (UE2 MakeCacheID).
inline QWORD MakeCacheID(INT Base)
{
    return GCacheIdCounter++ * 256 + Base;
}

#pragma pack(push, 4)
class FRenderResource_A2F40 {
public:
    virtual INT GetCacheIdSlot();
    FArray Items;
    QWORD CacheId;
    INT Revision;
    FRenderResource_A2F40();
};
#pragma pack(pop)

__declspec(noinline) FRenderResource_A2F40::FRenderResource_A2F40()
{
    CacheId = MakeCacheID(0xE1);
    Revision = 0;
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_a2f40(void *Mem)
{
    Escape(new(Mem) FRenderResource_A2F40);
}
