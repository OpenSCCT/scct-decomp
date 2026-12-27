// versus_string_property_text.cpp -- serializing a string property
#include "property_text.h"
#include "property_types.h"

FArchive &operator<<(FArchive &Ar, FString &String);

// UStrProperty::SerializeItem
void UStrProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(FString *)Value;
}
