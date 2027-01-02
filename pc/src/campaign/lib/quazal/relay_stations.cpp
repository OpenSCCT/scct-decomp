// relay_stations.cpp -- finds a station that passes messages on to another one, from StationConnectionManager.cpp
#include "do_class.h"
#include "duplicated_object.h"
#include "pseudo_global_variable.h"
#include "selection_iterators.h"

namespace Quazal {

// VIEW: part of StationConnectionManager, to be joined with station_connections.h
class StationConnectionManager {
public:
    DOHandle FindRelay(DOHandle station);                                               // 0x4dbc00
};

// VIEW: part of Station and StationClass, to be joined with station_definition.h
// The program's own texts name both. The methods' names are invented.
class Station {
public:
    bool HasConnection();                                                               // 0x47d750
    bool IsRemote();                                                                    // 0x47eac0
};

class StationClass {
public:
    static unsigned int s_id;
};

typedef DORefOf<Station, StationClass> StationRef;

// VIEW: part of Session, to be joined with session_definition.h
class Session {
public:
    static DOHandle GetCurrent();                                                       // 0x47ff70: invented name
    static unsigned char GetRole();                                                     // 0x4810c0: invented name
};

// VIEW: part of MessageSink, to be joined with message_sink.h
// Lets the program decide how stations reach each other. The names are invented.
class MessageSink : public RootObject {
public:
    virtual ~MessageSink();                                     // slot 0
    virtual void unk_slot_1();
    virtual void unk_slot_2();
    virtual void unk_slot_3();
    virtual DOHandle ChooseRelay(DOHandle station);             // slot 4

    static PseudoGlobalVariable<MessageSink *> s_pInstance;     // 0x1131b1e0
};

// StationConnectionManager::FindRelay -- the master of the session or any station with a connection. The name is
// invented.
DOHandle StationConnectionManager::FindRelay(DOHandle station)
{
    if (MessageSink::s_pInstance.Get() != 0) {
        DOHandle relay = MessageSink::s_pInstance.Get()->ChooseRelay(station);
        if (relay != DOHandle(0)) {
            return relay;
        }
    }
    if (Session::GetRole() != 1) {
        {
            StationRef master(Session::GetCurrent());
            if (master.IsValid() && master.GetObject()->HasConnection()) {
                return master.GetHandle();
            }
        }
        for (StationIterator i; !i.IsAtEnd(); i.Advance(false)) {
            if (i.GetObject()->IsRemote() && i.GetObject()->HasConnection()) {
                return i.GetHandle();
            }
        }
    }
    return DOHandle(0);
}

} // namespace Quazal
