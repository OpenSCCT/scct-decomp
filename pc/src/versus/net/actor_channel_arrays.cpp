// Work item 0184: TArray<BYTE> copy constructor (0xe1a90), LTCG build:
// `this` on the stack (ret 4), source array in EDI.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"


void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

class FArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
protected:
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (ArrayMax == 0)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }
public:
    ~FArray();
};

template<class T> class TArray : public FArray {
public:
    TArray(const TArray &Other) : FArray(Other.ArrayNum, sizeof(T))
    {
        appMemcpy(Data, Other.Data, ArrayNum * sizeof(T));
    }
};

template class TArray<BYTE>;

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Escape(void *);
void Driver_e1a90(TArray<BYTE> *Dest, const TArray<BYTE> &Src)
{
    Escape(&GMalloc);
    new (Dest) TArray<BYTE>(Src);
}
