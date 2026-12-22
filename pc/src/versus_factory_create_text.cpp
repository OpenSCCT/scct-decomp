// versus_factory_create_text.cpp -- the factory base class makes nothing from text
#include "versus_build.h"
#include "unreal_types.h"

class ULevel;
class UObject;
class UClass;
class FFeedbackContext;

struct FName {
    INT Index;
};

// Core.Factory. Only the function at slot 22 of the vtable 0x10c0ced0 is declared.
class UFactory {
public:
    virtual UObject *FactoryCreateText(ULevel *InLevel, UClass *Class, UObject *InOuter,
        FName InName, DWORD InFlags, UObject *Context, const TCHAR *Type, const TCHAR *&Buffer,
        const TCHAR *BufferEnd, FFeedbackContext *Warn);
};

// UFactory::FactoryCreateText
UObject *UFactory::FactoryCreateText(ULevel *InLevel, UClass *Class, UObject *InOuter,
    FName InName, DWORD InFlags, UObject *Context, const TCHAR *Type, const TCHAR *&Buffer,
    const TCHAR *BufferEnd, FFeedbackContext *Warn)
{
    return 0;
}
