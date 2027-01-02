// udp_transport_work.cpp -- the thread or the job that keeps the UDP transport running, from UDPTransport.cpp
#include "udp_transport.h"

#include "last_error.h"

namespace Quazal {

// VIEW: InstanceTable::Get with its body, to be joined with instance_table.h. The compiler places it in a loop.
inline InstanceControl *InstanceTable::Get(unsigned int index, unsigned int context)
{
    if (context == 0) {
        return (InstanceControl *)InstanceContext::Get(index);
    }
    if (context >= m_pContexts->size()) {
        SignalError(0, 0, 0xe0000003, 0);
        return (InstanceControl *)0xffffffff;
    }
    return (InstanceControl *)(*m_pContexts)[context]->Get(index);
}

namespace Context {
    bool HasSeveral();                                                                  // 0x498f80: invented name
}

void SleepFor(unsigned int milliseconds);                                               // 0x498230

// FAKEMATCH: L"UDPTransport.cpp" once more; the original was built without the merging of equal texts
extern const wchar_t g_szUDPTransport2[];

// Lets the scheduler keep the transport running. The name is invented.
class UDPTransportJob : public Job {
public:
    UDPTransportJob(const String &name, UDPTransport *transport);                       // 0x4c8960
    virtual void Prepare();
    virtual void Execute();

private:
    UDPTransport *m_pTransport;     // +0x64
};

// UDPTransportJob::UDPTransportJob -- keeps the transport. The name follows from the class.
UDPTransportJob::UDPTransportJob(const String &name, UDPTransport *transport) : Job(name)
{
    m_pTransport = transport;
}

// UDPTransport::RunThread -- works until the transport goes away. The name is invented.
void UDPTransport::RunThread(void *unread)
{
    if (Context::HasSeveral()) {
        Context::Switch(m_context);
    }
    while (!m_bStopping) {
        if (m_sockets.size() == 0) {
            SleepFor(50);
        } else {
            unsigned int milliseconds = m_waitTime;
            if (m_notifier.Wait(milliseconds)) {
                HandleCompletions();
            }
            {
                ScopedLock lock(Scheduler::GetDispatchLock());
                for (StreamMap::iterator i = m_streams.begin(); i != m_streams.end(); ++i) {
                    i->second->Update();
                }
            }
            DeliverWaitingPackets();
            SendWaitingPackets();
        }
    }
}

// UDPTransport::TransportJob -- one round of work for the scheduler. The name is from its text.
void UDPTransport::TransportJob()
{
    if (m_sockets.size() != 0) {
        ProfiledBlock block(&m_profile);
        DeliverWaitingPackets();
        SendWaitingPackets();
        for (StreamMap::iterator i = m_streams.begin(); i != m_streams.end(); ++i) {
            i->second->Update();
        }
        while (m_notifier.Wait(0)) {
            HandleCompletions();
            DeliverWaitingPackets();
            SendWaitingPackets();
            for (StreamMap::iterator j = m_streams.begin(); j != m_streams.end(); ++j) {
                j->second->Update();
            }
        }
    }
}

extern bool g_bUseTransportThread;                                                      // 0x111ca7ac

// UDPTransport::StartWork -- starts the thread, or the job where the library must not use threads. The name is invented.
void UDPTransport::StartWork()
{
    if (g_bUseTransportThread) {
        if (m_pThread == 0) {
            m_pThread = new (L"UDPTransport.cpp", 0xe3) ObjectThread<UDPTransport, void *>(L"Transport Thread");
            m_pThread->SetPriority(2);
            ((ObjectThread<UDPTransport, void *> *)m_pThread)->Launch(this, &UDPTransport::RunThread, 0, true);
        }
    } else if (m_pJob == 0) {
        if (Scheduler::GetInstance() != 0) {
            m_pJob = new (g_szUDPTransport2, 0xed) UDPTransportJob(L"UDPTransport::TransportJob", this);
            m_pJob->AddReference();
            Scheduler::GetInstance()->AddPeriodicJob(m_pJob);
        }
    }
}

} // namespace Quazal
