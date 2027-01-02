// global_property.cpp -- a setting that is changed for all objects of a class
#include "class.h"
#include "object_iterator.h"
#include "property.h"

// UObject::GlobalSetProperty (0x3df7c0): the value goes into the defaults of the class and into its file of settings,
// with Immediate into all living objects of the class too
void UObject::GlobalSetProperty(const TCHAR *Value, UClass *Class, UProperty *Property, INT Offset, UBOOL Immediate)
{
    if (Immediate) {
        for (FObjectIterator It(UObject::StaticClass()); It; ++It) {
            if ((*It)->IsA(Class)) {
                Property->ImportText(Value, (BYTE *)*It + Offset, 1);
                (*It)->PostEditChange();
            }
        }
    }
    Property->ImportText(Value, &Class->Defaults(0) + Offset, 1);
    Class->GetDefaultObject()->SaveConfig();
}
