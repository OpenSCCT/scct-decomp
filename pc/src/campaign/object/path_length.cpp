// path_length.cpp -- how long the full path of an object is
#include "../core/app_strings.h"
#include "class.h"

// VIEW: part of UObject, to be joined with object.h
class UMeasuredObject : public UObject {
public:
    INT GetPathNameLength() const;
};

// UObject::GetPathNameLength (0x3d8ff0). The name is invented.
INT UMeasuredObject::GetPathNameLength() const
{
    TCHAR Text[128];
    GetPathName(0, Text);
    return appStrlen(Text);
}
