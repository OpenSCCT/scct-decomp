// linker_save_references.cpp -- names and objects in a package file that is written: their numbers in its tables
#include "linker.h"

// ULinkerSave::operator<< (0x3df090): the number of a name in the name table
FArchive &ULinkerSave::operator<<(FName &Name)
{
    INT Number = NameIndices(Name.GetIndex());
    return *this << *(FCompactIndex *)&Number;
}

// ULinkerSave::operator<< (0x3df0c0): the number of an object, above 0 an export and below 0 an import, 0 for none
FArchive &ULinkerSave::operator<<(UObject *&Object)
{
    INT Number = Object ? ObjectIndices(Object->GetIndex()) : 0;
    return *this << *(FCompactIndex *)&Number;
}
