// versus_string_property_text.cpp -- serializing a string property
#include "versus_property_text.h"

FArchive &operator<<(FArchive &Ar, FString &String);

class UStrProperty : public UProperty {
public:
    virtual void SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const;
};

// UStrProperty::SerializeItem
void UStrProperty::SerializeItem(FArchive &Ar, void *Value, INT MaxReadBytes) const
{
    Ar << *(FString *)Value;
}
