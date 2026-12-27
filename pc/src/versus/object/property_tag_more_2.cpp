// property_tag_more_2.cpp -- the value of a saved property
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "property_types.h"
#include "uclass.h"
#include "property_tag.h"

// FAKEMATCH: the original is FPropertyTag::SerializeTaggedProperty itself, kept out of line.
void FPropertyTag::SerializeTaggedPropertyCall(FArchive &Ar, UProperty *Property, BYTE *Value,
    INT MaxReadBytes)
{
    SerializeTaggedProperty(Ar, Property, Value, MaxReadBytes, 0);
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_3bdd0(FPropertyTag *Tag, FArchive &Ar, UProperty *Property, BYTE *Value, INT MaxReadBytes)
{
    Escape(&UBoolProperty::PrivateStaticClass);
    Tag->SerializeTaggedPropertyCall(Ar, Property, Value, MaxReadBytes);
}
