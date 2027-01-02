// station_connection_requests.cpp -- checks who wants to connect to this station, from StationConnectionManager.cpp
#include "station_connection_manager.h"

#include "instance_table.h"
#include "log.h"

namespace Quazal {

// VIEW: DOHandle with a destructor, to be joined with do_handle.h
// A condition with temporary numbers keeps the flag that the destructor needs. The name is invented.
class StationNumber : public DOHandle {
public:
    ~StationNumber() {}
};

StationNumber GetLocalStation();                                                        // 0x47e0d0

// VIEW: part of the class with the function at 0x4b6cd0
// Answers stations that look for sessions. The names are invented.
class SessionDiscovery {
public:
    void Answer(int first, int second, int third);                                      // 0x4b6cd0
};

// VIEW: part of NetworkControl, to be joined with network_control.h
// The sixth entry of the table. The names are invented.
class NetworkControl : public InstanceControl {
public:
    static NetworkControl *GetCurrent()
    {
        return (NetworkControl *)InstanceTable::GetControl(InstanceControl::INDEX_SESSION_DISCOVERY);
    }

    StationConnectionManager *GetConnectionManager() const { return m_pConnectionManager; }
    SessionDiscovery *GetSessionDiscovery() const { return m_pSessionDiscovery; }

private:
    unsigned int unk_14;            // +0x14
    StationConnectionManager *m_pConnectionManager;     // +0x18
    unsigned int unk_1c[3];         // +0x1c
    SessionDiscovery *m_pSessionDiscovery;  // +0x28
};

// ConnectionManager::Start -- lets other stations connect. The name is invented.
void ConnectionManager::Start()
{
    m_bStarted = true;
}

// operator!= -- whether the result is another one. The name is invented.
inline bool operator!=(const Result &result, const bool &success)                       // 0x4dba10
{
    return !(result == success);
}

// StationConnectionManager::AcceptRequest -- both stations must agree on who they are. The name is invented.
bool StationConnectionManager::AcceptRequest(int, int, Buffer *request, EndPoint *endPoint)
{
    DOHandle sender;
    DOHandle receiver;
    if (request != 0) {
        {
            Message message(request);
            message >> sender;
            message >> receiver;
            if (message.GetResult() != true) {
                Log::Printf(LOG_CRITICAL, L"StationConnectionManager received an invalid connection request.  "
                    L"Failed to extract the connection data.");
                endPoint->Trace(1);
                return false;
            }
        }
        if (receiver != DOHandle(0) && GetLocalStation() != DOHandle(0)) {
            if (!(receiver == GetLocalStation())) {
                Log::Printf(LOG_CRITICAL, L"StationConnectionManager received an invalid connection request.  "
                    L"%x connected to %x, thinking it was %x.", sender, GetLocalStation(), receiver);
                return false;
            }
        }
        if (sender != DOHandle(0)) {
            endPoint->SetContext(sender.GetValue());
        }
        request->Clear();
        return true;
    }
    Log::Printf(LOG_ERROR,
        L"StationConnectionManager received an invalid connection request (no connection buffer)");
    return false;
}

// StationConnectionManager::GetInstance -- the manager of the current context. The name is invented.
StationConnectionManager *StationConnectionManager::GetInstance()
{
    return NetworkControl::GetCurrent()->GetConnectionManager();
}

// StationConnectionManager::unk_slot_1 -- passes the three values on. What they stand for is not known.
void StationConnectionManager::unk_slot_1(int first, int second, int third)
{
    Context::SetCurrent(m_context);
    NetworkControl::GetCurrent()->GetSessionDiscovery()->Answer(first, second, third);
}

} // namespace Quazal
