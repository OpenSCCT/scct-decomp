// versus_property_size_link.cpp -- counts the bytes of object and name references

#include "versus_property_size_archive.h"

// FArchivePropertySize::operator<<
FArchive &FArchivePropertySize::operator<<(UObject *&Object)
{
    INT Index = Saver->MapObject(Object);
    return *this << *(FCompactIndex *)&Index;
}

// FArchivePropertySize::operator<<
FArchive &FArchivePropertySize::operator<<(FName &Name)
{
    INT Index = Saver->MapName(&Name);
    return *this << *(FCompactIndex *)&Index;
}
