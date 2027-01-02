// full_path.h -- the path of an object where the compiler puts it in line
#ifndef CAMPAIGN_OBJECT_FULL_PATH_H
#define CAMPAIGN_OBJECT_FULL_PATH_H

#include "../core/app_strings.h"
#include "../core/app_text.h"
#include "class.h"

// UObject::GetPathName, in line as well as a function of its own (0x3d8f20): the names of the owners and of the object,
// with points between them
// VIEW: part of UObject, to be joined with object.h
__forceinline const TCHAR *GetFullPath(const UObject *Object)
{
    TCHAR *Text = appStaticString1024();
    if (Object) {
        *Text = 0;
        if (Object->Outer) {
            Object->Outer->GetPathName(0, Text);
            appStrcat(Text, L".");
        }
        appStrcat(Text, Object->GetName());
    } else {
        appSprintf(Text, L"None");
    }
    return Text;
}

#endif // CAMPAIGN_OBJECT_FULL_PATH_H
