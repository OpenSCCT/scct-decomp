// Work item 0347: RVA 0x110d40-0x111046.
#include "../build.h"
#include "../core/memory_allocator.h"
#include "../core/memory_operators.h"
#include "../object/object.h"
#include "../object/object_destroy.h"


// 0x110de0: frees a heap block held at offset 8 (FArray-like Data pointer).
// Owner unidentified; neutral name.
struct UnnamedClass_110de0 {
    INT unk_0;
    INT unk_4;
    void *Data;
    void Free();
};
void UnnamedClass_110de0::Free()
{
    if (Data)
        GMalloc->Free(Data);
    Data = 0;
}

// 0x110d40: destructor of a UObject subclass (the deleting destructor at
// 0x110d10 is UFont's, so this is likely UFont::~UFont).

// Member destructors (RVA 0x1f20d0, 0x17bf30, 0x110ca0): LTCG gave them
// `this` on the stack. Bodies stand in so the linker sees local functions.
class FArray {
public:
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};
struct FMember28 : public FArray { __declspec(noinline) ~FMember28() { Release(this, ArrayNum); } static void Release(FMember28 *, INT); };
struct FMember34 : public FArray { __declspec(noinline) ~FMember34() { Release(this, ArrayNum); } static void Release(FMember34 *, INT); };
struct FMember40 : public FArray { __declspec(noinline) ~FMember40() { Release(this, ArrayNum); } static void Release(FMember40 *, INT); };

class UFont : public UObject {
public:
    FMember28 M28;
    FMember34 M34;
    FMember40 M40;
    virtual ~UFont();
};

UFont::~UFont()
{
    ConditionalDestroy();
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_110d40(UFont *A, UFont *B)
{
    A->UFont::~UFont();
    B->UFont::~UFont();
    Escape(A);
}
