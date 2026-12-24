// w4_item_0148.cpp -- UGUIList sorting (CompareListElem, FGUIListElem copy ctor, UGUIList::execSortList)

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../engine/engine_globals.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "gui_controls.h"
#include "list_elem_destroy.h"

extern "C" __declspec(dllimport) INT __cdecl _wcsicmp(const TCHAR *String1, const TCHAR *String2);
extern "C" __declspec(dllimport) void __cdecl qsort(
    void *Base,
    unsigned int Num,
    unsigned int Width,
    INT (__cdecl *Compare)(const void *, const void *));

struct FGuid;

struct FFrame : public FOutputDevice {
    void *Node;
    UObject *Object;
    BYTE *Code;
    BYTE *Locals;
};

// File-scope pointer holding the list currently being sorted by qsort (originally static).

// CompareListElem -- qsort comparator for UGUIList::Elements (RVA 0x15e170)
INT __cdecl CompareListElem(const void *A, const void *B)
{
    const FGUIListElem *ElemA = (const FGUIListElem *)A;
    const FGUIListElem *ElemB = (const FGUIListElem *)B;
    if (GSortingList)
        return GSortingList->delegateCompareItem(*ElemA, *ElemB);
    return _wcsicmp(*ElemA->Item, *ElemB->Item);
}

// UGUIList::execSortList (RVA 0x15e290)
void UGUIList::execSortList(FFrame &Stack, void *const Result)
{
    Stack.Code++;
    if (__CompareItem__Delegate.Object && !__CompareItem__Delegate.Object->IsPendingKill())
        GSortingList = this;
    else
        GSortingList = 0;
    qsort(&Elements(0), Elements.Num(), sizeof(FGUIListElem), CompareListElem);
}

// Scaffolding for LTCG link, not part of the unit.
void Escape(void *);
void Driver_15e170(UGUIList *List, FFrame *Stack, void *Result)
{
    Escape(&GSortingList);
    List->execSortList(*Stack, Result);
}
