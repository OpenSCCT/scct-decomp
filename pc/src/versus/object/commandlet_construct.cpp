// commandlet_construct.cpp -- the constructor of Core.Commandlet
//
// Member names and offsets are those of the script package Core. The constructor leaves the
// strings to the class object. Its unwind code releases the four single strings through
// FString::~FString and the elements of the two arrays through FStringNoInit::~FStringNoInit.
#include "object_construction.h"
#include "../core/string_no_init.h"

// Core.Commandlet
class UCommandlet : public UObject {
public:
    UCommandlet()
        : HelpCmd(E_NoInit), HelpOneLiner(E_NoInit), HelpUsage(E_NoInit), HelpWebLink(E_NoInit) {}
    virtual ~UCommandlet();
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

// InternalConstructor
void UCommandlet::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UCommandlet;
}

// Scaffolding for the link, not part of the unit.
void Driver_Commandlet(void *Storage, void *Other)
{
    UCommandlet::InternalConstructor(Storage);
    UCommandlet::InternalConstructor(Other);
}
