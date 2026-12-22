// versus_tcp_net_driver_properties.cpp -- the configured switches of IpDrv.TcpNetDriver
#include "versus_build.h"
#include "versus_native_properties.h"

// Property names and categories, by their index in the global name table.
static const EName NAME_AllowPlayerPortUnreach = (EName)442;
static const EName NAME_LogPortUnreach = (EName)443;
static const EName NAME_Client = (EName)611;

enum { RF_Public = 4, CPF_Config = 0x4000 };

#define STRUCT_OFFSET(type, member) ((INT)&((type *)0)->member)

class UTcpNetDriver : public UObject {
public:
    BYTE  unk_28[0x51c - 0x28];
    UBOOL AllowPlayerPortUnreach;       // +0x51c
    UBOOL LogPortUnreach;               // +0x520

    void StaticConstructor();
};

// UTcpNetDriver::StaticConstructor
void UTcpNetDriver::StaticConstructor()
{
    new (GetClass(), NAME_AllowPlayerPortUnreach, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UTcpNetDriver, AllowPlayerPortUnreach), NAME_Client, CPF_Config);
    new (GetClass(), NAME_LogPortUnreach, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UTcpNetDriver, LogPortUnreach), NAME_Client, CPF_Config);
}
