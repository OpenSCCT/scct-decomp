// versus_class_tree_usage.cpp -- counting the classes of a tree and the objects made from them
#include "versus_object_iterator.h"
#include "versus_hud_globals.h"
#include "versus_object_text_globals.h"

// Text of the line for the class being listed. Retail builds it but no longer prints it.

// The last row of spaces made, and its length.
INT SpaceCount = -1;

// Retail keeps this text in writable data, apart from the pooled literals.
TCHAR ChildlessMark[] = L"*";

// MakeSpaces: a row of Count spaces. Name invented from its role.
inline const TCHAR *MakeSpaces(INT Count)
{
    if (Count != SpaceCount) {
        for (SpaceCount = 0; SpaceCount < Count; SpaceCount++)
            SpaceRow[SpaceCount] = ' ';
        SpaceRow[Count] = 0;
    }
    return SpaceRow;
}

// CountClassTree: adds a class and all of its children to the class count, and with bCountObjects
// adds the objects of each to the object count and their size to the byte count. Name invented
// from that role.
void CountClassTree(UClass *Class, FOutputDevice &Ar, INT Indent, INT *ClassCount,
    bool bCountObjects, INT *ObjectCount, INT *ObjectBytes)
{
    INT ChildCount = 0;
    {
        for (TObjectIterator<UClass> It; It; ++It)
            if (It->GetSuperClass() == Class)
                ChildCount++;
    }

    if (ChildCount)
        wcscpy(ClassLine, MakeSpaces(Indent));
    else {
        wcscpy(ClassLine, ChildlessMark);
        wcscat(ClassLine, MakeSpaces(Indent - 1));
    }

    if (bCountObjects) {
        INT Count = 0;
        {
            for (FObjectIterator It; It; ++It)
                if (It->GetClass() == Class)
                    Count++;
        }
        *ObjectCount += Count;
        *ObjectBytes += Count * Class->GetPropertiesSize();
    }

    ++*ClassCount;
    for (TObjectIterator<UClass> It; It; ++It)
        if (It->GetSuperClass() == Class)
            CountClassTree(*It, Ar, Indent + 6, ClassCount, bCountObjects, ObjectCount,
                ObjectBytes);
}
