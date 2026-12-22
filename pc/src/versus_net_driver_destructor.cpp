// versus_net_driver_destructor.cpp -- the destructor of the network driver
//
// The class is identified by the member it owns: the client connections at +0x2c.
#include "versus_member_array_types.h"

// The second base of a subsystem: the console command handler, without a destructor.
class FExec {
public:
    virtual UBOOL Exec(const TCHAR *Cmd, class FOutputDevice &Ar);
};

// Engine.Subsystem; its destructor is at RVA 0xcac0.
class USubsystem : public UObject, public FExec {
public:
    virtual ~USubsystem();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UNetConnection;

// Engine.NetDriver, as far as its destructor shows it.
class UNetDriver : public USubsystem {
public:
    virtual ~UNetDriver();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    TArray<UNetConnection *> ClientConnections;     // +0x2c
};

UNetDriver::~UNetDriver()
{
    ConditionalDestroy();
}
