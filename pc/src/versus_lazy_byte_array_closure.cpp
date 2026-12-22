// versus_lazy_byte_array_closure.cpp -- the default constructor of a lazy byte array
//
// TLazyArray's constructor has a default argument, so an array of them needs a function without
// arguments that supplies it. The compiler writes one, and 0x10a6b0 is it.
#include "versus_malloc.h"
#include "versus_archive.h"

class FArray {
public:
    FArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"Farray::protectedcstor");
    }

    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    TArray(INT InNum) : FArray(InNum, sizeof(T)) {}
};

class FLazyLoader {
public:
    FLazyLoader() : SavedAr(0), SavedPos(0) {}
    virtual void Load() = 0;
    virtual void Unload() = 0;

    FArchive *SavedAr;
    INT SavedPos;
};

template <class T> class TLazyArray : public FLazyLoader, public TArray<T> {
public:
    __declspec(noinline) TLazyArray(INT InNum = 0) : TArray<T>(InNum) {}
    ~TLazyArray();                      // 0xa8df0 for bytes
    void Load();
    void Unload();
};

// The two mips of a stored page of light maps, whose constructor is 0x10a5c0.
struct FLightMapMips {
    TLazyArray<BYTE> Mips[2];
};

// Scaffolding for the link, not part of the unit.
void Escape(void *);
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_Mips(void *Mem)
{
    Escape(&GMalloc);
    Escape(new (Mem) FLightMapMips);
}
