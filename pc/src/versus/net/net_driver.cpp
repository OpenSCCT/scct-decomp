// net_driver.cpp -- the destructor of the network driver
//
// The class is identified by the member it owns: the client connections at +0x2c.
#include "../core/member_array_types.h"
#include "../core/exec.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"
#include "../object/subsystem.h"

// Engine.Subsystem; its destructor is at RVA 0xcac0.

class UNetConnection;

// Engine.NetDriver, as far as its destructor shows it.
class UNetDriver : public USubsystem, public FExec {
public:
    virtual ~UNetDriver();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);

    TArray<UNetConnection *> ClientConnections;     // +0x2c
};

UNetDriver::~UNetDriver()
{
    ConditionalDestroy();
}
