// linker_references.cpp -- names and objects in package files: their numbers in the tables of the package
#include "linker.h"

// ULinkerLoad::operator<< (0x3deef0): the number of an object, above 0 an export and below 0 an import
FArchive &ULinkerLoad::operator<<(UObject *&Object)
{
    INT Index;
    *Loader << *(FCompactIndex *)&Index;
    Object = IndexToObject(Index);
    return *this;
}

// ULinkerLoad::operator<< (0x3def30): the number of a name
FArchive &ULinkerLoad::operator<<(FName &Name)
{
    INT Index;
    *Loader << *(FCompactIndex *)&Index;
    Name = *(FName *)&NameMap(Index);
    return *this;
}
