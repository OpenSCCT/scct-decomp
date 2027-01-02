// object_full_name.cpp -- the name of an object with its class in front
#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "class.h"

// UObject::GetFullName (0x3d8f90): the class and the path, "None" without an object
const TCHAR *UObject::GetFullName(TCHAR *Text) const
{
    if (!Text)
        Text = appStaticString1024();
    if (this) {
        appSprintf(Text, L"%s ", GetClass()->GetName());
        GetPathName(0, Text + appStrlen(Text));
    } else {
        appStrcpy(Text, L"None");
    }
    return Text;
}
