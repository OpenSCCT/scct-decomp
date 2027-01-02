// property_search.cpp -- the variable of a class that a notification of an animation sets
#include "../object/field_iterator.h"
#include "../object/property.h"

// FindField for the variables of a class. VIEW: the body of object/field_iterator.h, to be joined with that header. This copy takes
// the text of the name itself in place of GetName.
template<> UProperty *FindField<UProperty>(UStruct *Owner, const TCHAR *Name)
{
    for (TFieldIterator<UProperty> It(Owner); It; ++It) {
        if (appStricmp(*It->Name, Name) == 0)
            return *It;
    }
    return 0;
}
