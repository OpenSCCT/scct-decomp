// control_channel.cpp -- UControlChannel, which carries lines of text to the other side
#include "channels.h"
#include "net_driver.h"
#include "network_notify.h"
#include "../core/memory_operators.h"
#include "../object/object_destroy.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }

FArchive &operator<<(FArchive &Ar, FString &Text);

// UControlChannel::InternalConstructor
void UControlChannel::InternalConstructor(void *Mem)
{
    new (Mem) UControlChannel;
}

// UControlChannel::~UControlChannel
UControlChannel::~UControlChannel()
{
    ConditionalDestroy();
}

// UControlChannel::Destroy
void UControlChannel::Destroy()
{
    if (RouteDestroy())
        return;
    UChannel::Destroy();
}

// UControlChannel::ReceivedBunch hands on one line after the other.
void UControlChannel::ReceivedBunch(FInBunch &Bunch)
{
    for (;;) {
        FString Text;
        Bunch << Text;
        if (Bunch.IsError())
            break;
        Connection->Driver->Notify->NotifyReceivedText(Connection, *Text);
    }
}

// UControlChannel::Serialize sends a line.
void UControlChannel::Serialize(const TCHAR *Text, EName Event)
{
    FOutBunch Bunch(this, 0);
    Bunch.bReliable = 1;
    FString Line = Text;
    Bunch << Line;
    if (!Bunch.IsError())
        SendBunch(&Bunch, 1);
}

// Scaffolding for the link, not part of the units: the object needs the class's tables.
void Escape(void *);
void Driver_ControlChannel(void *Mem)
{
    Escape(new (Mem) UControlChannel);
}
