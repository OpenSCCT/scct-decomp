// versus_ufactory_destructor.cpp -- UFactory's destructor
#include "versus_core_class.h"
#include "versus_memory_operators.h"

enum {
    RF_Destroyed = 0x800000,
    RF_DebugDestroy = 0x80000000
};

// Core.Factory: makes objects from files or text. Member names are invented.
class UFactory : public UObject {
public:
    virtual ~UFactory();

    void ConditionalDestroy()
    {
        if (Index != -1 && !(ObjectFlags & RF_Destroyed)) {
            ObjectFlags &= ~RF_DebugDestroy;
            ObjectFlags |= RF_Destroyed;
            Destroy();
        }
    }

    UClass *SupportedClass;
    UClass *ContextClass;
    FString Description;
    FString InContextCommand;
    FString OutOfContextCommand;
    TArray<FString> Formats;
};

// UFactory::~UFactory
UFactory::~UFactory()
{
    ConditionalDestroy();
}
