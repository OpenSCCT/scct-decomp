// campaign_leaf_483ac0.cpp -- function at VA 0x10d83ac0, from ObjDup/DOClassesTable.h (the wide
// file name and line 36 it passes to the allocating operator new). It creates the 8-byte table at
// 0x1131b198 on first use (constructor at 0x10db3b00), asks it for the entry of a class id
// (method at 0x10db3c90) and, when there is none, logs "DOClass for class ID %x cannot be found."
// at level 4 through 0x10d97ba0. The function and parameter names are invented.

#include "campaign_global_1131b198.h"

void* operator new(unsigned int Size, const unsigned short* File, int Line);
void Unk_10d97ba0(int Level, const unsigned short* Format, ...);

// Unk_10d83ac0
UnkType_1131b198_Entry* Unk_10d83ac0(unsigned int ClassId)
{
    UnkType_1131b198_Entry* Entry;

    if ( GUnk_1131b198 == 0 )
    {
        GUnk_1131b198 = new(L"..\\ObjDup/DOClassesTable.h", 0x24) UnkType_1131b198;
    }
    Entry = GUnk_1131b198->Unk_10db3c90(ClassId);
    if ( Entry == 0 )
    {
        Unk_10d97ba0(4, L"DOClass for class ID %x cannot be found.", ClassId);
    }
    return Entry;
}
