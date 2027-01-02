// participant_addresses.cpp -- the addresses of the stations that take part in a session
#include <list>

#include "transport_parts.h"

namespace Quazal {

// VIEW: part of JobJoinSession
class JobJoinSession {
public:
    void OnAnswer(bool accepted);                                                       // 0x4b5dd0: invented name
};

// One list of addresses for each station. The names are invented.
class ParticipantAddresses : public RootObject {
public:
    virtual ~ParticipantAddresses();                                                    // slot 0: 0x4db910

    void OnAnswer(bool accepted);                                                       // 0x4db4b0
    void Trace(unsigned int kinds);                                                     // 0x4db6d0
    void Clear();                                                                       // 0x4db880

private:
    List<List<StationURL> > m_addresses;    // +0x04
    JobJoinSession *m_pJob;                 // +0x14
};

// ParticipantAddresses::OnAnswer -- tells the job that waits. The name is invented.
void ParticipantAddresses::OnAnswer(bool accepted)
{
    m_pJob->OnAnswer(accepted);
}

// ParticipantAddresses::Trace -- writes all addresses to the log. The name is invented.
void ParticipantAddresses::Trace(unsigned int kinds)
{
    for (List<List<StationURL> >::iterator station = m_addresses.begin(); station != m_addresses.end(); ++station) {
        for (List<StationURL>::iterator url = (*station).begin(); url != (*station).end(); ++url) {
            (*url).Trace(kinds);
        }
    }
}

// ParticipantAddresses::Clear -- forgets all stations. The name is invented.
void ParticipantAddresses::Clear()
{
    m_addresses.clear();
}

// ParticipantAddresses::~ParticipantAddresses -- nothing of its own.
ParticipantAddresses::~ParticipantAddresses()
{
}

// The list's functions for sorting need an order, which nothing in the image uses.
bool operator<(const StationURL &left, const StationURL &right);
bool operator==(const StationURL &left, const StationURL &right);

} // namespace Quazal

// The list's own functions, which stand between those of the class.
template class std::list<Quazal::List<Quazal::StationURL>, Quazal::MemAllocator<Quazal::List<Quazal::StationURL> > >;
