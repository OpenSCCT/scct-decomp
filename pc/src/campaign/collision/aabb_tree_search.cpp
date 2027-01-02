// aabb_tree_search.cpp -- AABT: gathers the objects of the leaves that a box or a line touches, and numbers them
#include "world_tree_views.h"
#include "../core/app_memory.h"
#include "../core/array_iterator.h"

extern "C" void *__cdecl _alloca(unsigned int Size);

// VIEW: part of AABT, to be joined with world_tree_views.h
class AABTFoundObjects : public AABT {
public:
    void AddFound(AABTObjectRef *First, AABTObjectRef *Last);   // 0x1deaa0
    void NumberObjects();                                       // 0x1e2720
    INT  GetHighestNumber();                                    // 0x1e0420
};

// An object with its number in the list of the tree. The name is invented.
struct FNumberedObject {
    void *Table;
    INT   Number;               // 0x4
};

// The order of two objects of a leaf is the order of their addresses.
inline UBOOL operator<(const AABTObjectRef &A, const AABTObjectRef &B) { return (DWORD)A.Object < (DWORD)B.Object; }
inline UBOOL operator>(const AABTObjectRef &A, const AABTObjectRef &B) { return (DWORD)A.Object > (DWORD)B.Object; }

// AABTFoundObjects::AddFound: merges the objects of a leaf into the ones found so far. Both runs are in the order of
// their addresses, and an object that lies in several leaves is kept once. The name is invented.
void AABTFoundObjects::AddFound(AABTObjectRef *First, AABTObjectRef *Last)
{
    AABTObjectRef *New = First;
    AABTObjectRef *Old = StackData;
    INT Size = ((StackTop - Old) + (Last - First)) * sizeof(AABTObjectRef);
    AABTObjectRef *Merged = Size == 0 ? 0 : (AABTObjectRef *)_alloca((Size + 7) & ~7);
    AABTObjectRef *Out = Merged;
    while (New != Last && Old != StackTop) {
        if (*New < *Old) {
            *Out = *New;
            New++;
        } else if (*New > *Old) {
            *Out = *Old;
            Old++;
        } else {
            *Out = *Old;
            Old++;
            New++;
        }
        Out++;
    }
    if (New != Last) {
        appMemcpy(Out, New, (Last - New) * sizeof(AABTObjectRef));
        Out += Last - New;
    } else {
        appMemcpy(Out, Old, (StackTop - Old) * sizeof(AABTObjectRef));
        Out += StackTop - Old;
    }
    AABTObjectRef *Items = StackData;
    INT Count = Out - Merged;
    if (Out - Merged > StackEnd - Items) {
        StackData = (AABTObjectRef *)GMalloc->Realloc(Items, Count * sizeof(AABTObjectRef), L"AABT");
        StackEnd = StackData + Count;
    }
    appMemcpy(StackData, Merged, Count * sizeof(AABTObjectRef));
    StackTop = StackData + Count;
}

// AABTFoundObjects::NumberObjects: gives every object its place in the list, counted from 1. The name is invented.
void AABTFoundObjects::NumberObjects()
{
    for (INT i = 0; i < Objects.Num(); i++)
        ((FNumberedObject *)Objects(i))->Number = i + 1;
}

// AABTFoundObjects::GetHighestNumber: the highest number that an object of the list has. The name is invented.
INT AABTFoundObjects::GetHighestNumber()
{
    INT Highest = 0;
    for (TArrayIterator<AABTObject *> It(Objects); It; ++It) {
        INT Number = ((FNumberedObject *)*It)->Number;
        if (Number > Highest)
            Highest = Number;
    }
    return Highest;
}
