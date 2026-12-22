// versus_server_commandlet_defaults.cpp -- UServerCommandlet::StaticConstructor
//
// Member names and offsets come from the script class index.
#include "versus_script_object_types.h"

// Core.Commandlet: 0x1dc bytes
class UCommandlet : public UObject {
public:
    virtual INT Main(const TCHAR *Parms);

    FString HelpCmd;
    FString HelpOneLiner;
    FString HelpUsage;
    FString HelpWebLink;
    FString HelpParm[16];
    FString HelpDesc[16];
    BITFIELD LogToStdout : 1;
    BITFIELD IsServer : 1;
    BITFIELD IsClient : 1;
    BITFIELD IsEditor : 1;
    BITFIELD LazyLoad : 1;
    BITFIELD ShowErrorCount : 1;
    BITFIELD ShowBanner : 1;
};

// Engine.ServerCommandlet: 0x1dc bytes
class UServerCommandlet : public UCommandlet {
public:
    void StaticConstructor();
};

// UServerCommandlet::StaticConstructor
void UServerCommandlet::StaticConstructor()
{
    LogToStdout = 1;
    IsServer = 1;
    IsClient = 0;
    IsEditor = 0;
    LazyLoad = 1;
}
