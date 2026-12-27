// tcp_net_driver_properties.cpp -- the configured switches of IpDrv.TcpNetDriver
#include "../build.h"
#include "../object/native_properties.h"
#include "../object/object_flags.h"
#include "tcp_net_classes.h"

// Property names and categories, by their index in the global name table.

enum { CPF_Config = 0x4000 };

#define STRUCT_OFFSET(type, member) ((INT)&((type *)0)->member)

// UTcpNetDriver::StaticConstructor
void UTcpNetDriver::StaticConstructor()
{
    new (GetClass(), NAME_AllowPlayerPortUnreach, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UTcpNetDriver, AllowPlayerPortUnreach), NAME_Client, CPF_Config);
    new (GetClass(), NAME_LogPortUnreach, RF_Public) UBoolProperty(EC_CppProperty,
        STRUCT_OFFSET(UTcpNetDriver, LogPortUnreach), NAME_Client, CPF_Config);
}
