// Work item w3 0313: Versus RVA 0x109630-0x1097b5 (LTCG objects, VC7.0 /GL).
// Six TArray<T>::Empty(INT Slack) instantiations (UE2 UnTemplate.h): destroy
// every element, then FArray::Empty(sizeof(T), Slack). After LTCG `this` is in
// ESI and Slack on the stack (ret 4). The element types are not recovered and
// carry neutral names after their size; their destructors live elsewhere.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"
#include "../core/archive.h"

class FArray
{
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
    ~FArray()
    {
        if (Data)
            GMalloc->Free(Data);
        Data = 0;
        ArrayNum = ArrayMax = 0;
    }
    void Empty(INT ElementSize, INT Slack);      // RVA 0x4550
};

template <class T> class TArray : public FArray
{
public:
    ~TArray();
    T &operator()(INT i) { return ((T *)Data)[i]; }
    void Empty(INT Slack = 0);
};

template <class T> __declspec(noinline) void TArray<T>::Empty(INT Slack)
{
    for (INT i = 0; i < ArrayNum; i++)
        (&(*this)(i))->~T();
    FArray::Empty(sizeof(T), Slack);
}

#include "model_elements.h"

void Touch(void *);  // stand-in body helper only

void Look(void *) throw();

// Stand-ins for the elements' destructors, defined here only so the link gives each call its retail
// convention. Retail's own have exception frames; the one at 0xa8a40 takes this in EAX.
__declspec(noinline) UnnamedElement_38::~UnnamedElement_38() { Touch(this); Touch(&Value24); }
__declspec(noinline) UnnamedElement_70::~UnnamedElement_70() {}
__declspec(noinline) FUnnamedRecord_109e80::~FUnnamedRecord_109e80() {}
__declspec(noinline) UnnamedElement_5c::~UnnamedElement_5c() { if (Records.Data) Look(Records.Data); }

// RVA 0x109630
template void TArray<FUnnamedEntry_34>::Empty(INT);
// RVA 0x109670
template void TArray<UnnamedElement_38>::Empty(INT);
// RVA 0x1096b0
template void TArray<UnnamedElement_70>::Empty(INT);
// RVA 0x1096f0
template void TArray<FUnnamedRecord_109e80>::Empty(INT);
// RVA 0x109730
template void TArray<UnnamedElement_5c>::Empty(INT);
// RVA 0x109770
template void TArray<UnnamedElement_2c>::Empty(INT);

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_109630(TArray<FUnnamedEntry_34> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
void Driver_109670(TArray<UnnamedElement_38> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
void Driver_1096b0(TArray<UnnamedElement_70> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
void Driver_1096f0(TArray<FUnnamedRecord_109e80> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
void Driver_109730(TArray<UnnamedElement_5c> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
void Driver_109770(TArray<UnnamedElement_2c> *A, INT S) { Escape(&GMalloc); A->Empty(S); A->Empty(S + 1); }
