// versus_ipdrv_net_classes.h -- the classes that carry the game's network traffic
//
// Class names come from the native class registrations, sizes and bases from the constructors.
#pragma once
#include "versus_core_natives.h"
#include "versus_core_exec.h"

// Engine.Player, as far as its constructor shows it: an object that is also an output device and
// that takes console commands.
class UPlayer : public UObject, public FOutputDevice, public FExec {
public:
    virtual ~UPlayer();
    virtual void Serialize(const TCHAR *Text, EName Event);
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UNetConnection : public UPlayer {
public:
    UNetConnection();
    virtual ~UNetConnection();
};

class UTcpipConnection : public UNetConnection {
public:
    virtual ~UTcpipConnection();
    static void InternalConstructor(void *X);
};

class USubsystem : public UObject, public FExec {
public:
    virtual ~USubsystem();
};

class UNetDriver : public USubsystem {
public:
    UNetDriver();
    virtual ~UNetDriver();
    virtual UBOOL Exec(const TCHAR *Cmd, FOutputDevice &Ar);
};

class UTcpNetDriver : public UNetDriver {
public:
    virtual ~UTcpNetDriver();
    static void InternalConstructor(void *X);
};

// Placement in the storage the object system allocated.
enum EInternal { EC_Internal };
inline void *operator new(unsigned int, EInternal *Storage) { return Storage; }
inline void operator delete(void *, EInternal *) {}
