// text_buffer.cpp -- UFactory's destructor
#include "class_core.h"
#include "../core/memory_operators.h"
#include "object_flags.h"
#include "object_destroy.h"


// Core.Factory: makes objects from files or text. Member names are invented.
class UFactory : public UObject {
public:
    virtual void Virtual22();
    virtual void Virtual23();
    virtual void Virtual24();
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
