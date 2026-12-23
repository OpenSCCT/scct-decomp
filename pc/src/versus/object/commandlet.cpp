// commandlet.cpp -- UCommandlet: a program run from the command line
#include "../core/name.h"
#include "../core/memory_operators.h"
#include "object.h"
#include "object_destroy.h"
#include "../core/containers.h"
#include "object_construction.h"
#include "../core/string_no_init.h"

enum { INDEX_NONE = -1 };

class UFunction;

// Core.Commandlet
class UCommandlet : public UObject {
public:
    UCommandlet()
        : HelpCmd(E_NoInit), HelpOneLiner(E_NoInit), HelpUsage(E_NoInit), HelpWebLink(E_NoInit) {}
    virtual ~UCommandlet();
    INT eventMain(const FString &InParms);
    static void InternalConstructor(void *Storage);

    FString       HelpCmd;
    FString       HelpOneLiner;
    FString       HelpUsage;
    FString       HelpWebLink;
    FStringNoInit HelpParm[16];
    FStringNoInit HelpDesc[16];
    BITFIELD      LogToStdout : 1;
    BITFIELD      IsServer : 1;
    BITFIELD      IsClient : 1;
    BITFIELD      IsEditor : 1;
    BITFIELD      LazyLoad : 1;
    BITFIELD      ShowErrorCount : 1;
    BITFIELD      ShowBanner : 1;
};

struct UCommandlet_eventMain_Parms {
    FString InParms;
    INT     ReturnValue;
};

// UCommandlet::~UCommandlet
UCommandlet::~UCommandlet()
{
    ConditionalDestroy();
}

// UCommandlet::eventMain
INT UCommandlet::eventMain(const FString &InParms)
{
    UCommandlet_eventMain_Parms Parms;
    Parms.InParms = InParms;
    ProcessEvent(FindFunctionChecked(NAME_Main), &Parms);
    return Parms.ReturnValue;
}

// InternalConstructor
void UCommandlet::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UCommandlet;
}

// Scaffolding for the link, not part of the units.
void Driver_Commandlet(void *Storage, void *Other)
{
    UCommandlet::InternalConstructor(Storage);
    UCommandlet::InternalConstructor(Other);
}
