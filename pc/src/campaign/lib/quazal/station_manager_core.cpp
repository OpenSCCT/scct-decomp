// station_manager_core.cpp -- keeps the jobs and the addresses of the other stations, from StationManager.cpp
#include "station_jobs.h"

#include <algorithm>

#include "job_scheduler.h"
#include "network_parts.h"

namespace Quazal {

// WriteURLs -- appends the addresses after their number. The name is invented.
void WriteURLs(Message &message, List<StationURL> &urls)
{
    message << (unsigned int)urls.size();
    List<StationURL>::iterator end = urls.end();
    for (List<StationURL>::iterator i = urls.begin(); i != end; ++i) {
        message << *i;
    }
}

// CreateKnownObject -- makes the object with this number. The name is invented.
DuplicatedObject *CreateKnownObject(DOHandle handle, DOHandle master, Generation generation);  // 0x4bc280

// StationManager::CreateStation -- makes the object of a station whose data are still to come. The name is invented.
DuplicatedObject *StationManager::CreateStation(DOHandle station)
{
    DuplicatedObject *object = CreateKnownObject(station, station, Generation(1));
    object->SetFlag(DuplicatedObject::FLAG_10);
    return object;
}

// StationManager::MayReach -- whether the station is not about to go. The name is invented.
bool StationManager::MayReach(DOHandle station)
{
    StationRef reference(station);
    if (reference.IsValid()) {
        if (reference.GetObject()->GetState() == StationState::Leaving) {
            return false;
        }
        if (reference.GetObject()->GetState() == StationState::LeavingOnFault) {
            return false;
        }
        if (reference.GetObject()->HasLostConnection()) {
            return false;
        }
    }
    return true;
}

// StationManager::GetInstance -- the manager of the current context. The name is invented.
StationManager *StationManager::GetInstance()
{
    return NetworkControl::GetCurrent()->GetStationManager();
}

// StationManager::IsFaulty -- whether the station has gone without a word. The name is invented.
bool StationManager::IsFaulty(DOHandle station)
{
    if (std::find(m_faulty.begin(), m_faulty.end(), station) == m_faulty.end()) {
        return false;
    }
    return true;
}

// StationManager::GetJob -- the last job for a station, or 0. The name is invented.
StationJob *StationManager::GetJob(DOHandle station) const
{
    JobMap::const_iterator i = m_jobs.find(station);
    if (i == m_jobs.end()) {
        return 0;
    }
    return (*i).second->GetLast();
}

// StationManager::GetConnectionState -- what a job does with the station, or whether it is connected. Invented name.
int StationManager::GetConnectionState(DOHandle station) const
{
    StationJob *job = GetJob(station);
    if (job != 0) {
        return job->GetStationState();
    }
    StationCallsRef reference(station);
    if (reference.IsValid()) {
        if (reference.GetObject()->HasFlag(DuplicatedObject::FLAG_IN_STORE)) {
            if (reference.GetObject()->HasConnection()) {
                return STATE_JOINING;
            }
            return STATE_JOINED;
        }
        return STATE_JOINED;
    }
    return STATE_JOINED;
}

// StationManager::TraceJobs -- writes the jobs for a station to the log. The name is invented.
void StationManager::TraceJobs(DOHandle station, unsigned int kinds)
{
    JobMap::iterator i = m_jobs.find(station);
    if (i != m_jobs.end()) {
        if ((*i).second->m_pCurrent != 0) {
            (*i).second->m_pCurrent->Trace(kinds);
        }
        if ((*i).second->m_pNext != 0) {
            (*i).second->m_pNext->Trace(kinds);
        }
    }
}

// StationManager::WriteStations -- appends the addresses of all stations. The name is invented.
void StationManager::WriteStations(Message *message)
{
    StationSelection stations(StationSelection::COPIES);
    *message << (unsigned short)stations.Count();
    stations.Start();
    while (!stations.IsAtEnd()) {
        List<StationURL> urls;
        stations.GetObject()->GetURLs(&urls);
        *message << stations.GetHandle().GetValue();
        WriteURLs(*message, urls);
        stations.Advance(false);
    }
}

// StationManager::Find -- the last job for a station, or 0. The name is invented.
StationJob *StationManager::Find(DOHandle station) const
{
    return GetJob(station);
}

// StationManager::OnJobDone -- begins the next job for a station. The name is invented.
void StationManager::OnJobDone(StationJob *job)
{
    JobMap::iterator i = m_jobs.find(job->GetStation());
    StationJobSlot *slot = (*i).second;
    if (job == slot->m_pCurrent) {
        StationJob *next = slot->m_pNext;
        slot->m_pCurrent = 0;
        if (next != 0) {
            slot->m_pNext = 0;
            slot->m_pCurrent = next;
            Scheduler::GetInstance()->Queue(next, false);
        } else {
            delete slot;
            m_jobs.erase(i);
        }
    } else {
        slot->m_pNext = 0;
    }
}

// ReadURLs -- reads the addresses after their number. The name is invented.
void ReadURLs(Message &message, List<StationURL> &urls)
{
    unsigned int count;
    urls.clear();
    message >> count;
    for (unsigned int i = 0; i < count; i++) {
        StationURL url;
        message >> url;
        urls.push_back(url);
    }
}

// StationManager::NoteFault -- remembers a station that has gone without a word. The name is invented.
void StationManager::NoteFault(DOHandle station)
{
    m_faulty.push_back(station);
}

// StationManager::AddJob -- begins a job for a station, or lets it wait for the one before. The name is invented.
void StationManager::AddJob(StationJob *job)
{
    StationJobSlot *slot;
    DOHandle station = job->GetStation();
    JobMap::iterator i = m_jobs.find(station);
    if (i != m_jobs.end()) {
        slot = (*i).second;
    } else {
        slot = new (L"StationManager.cpp", 0x80) StationJobSlot;
        m_jobs[station] = slot;
    }
    if (slot->m_pNext != 0) {
        slot->m_pNext->ReleaseReference();
        slot->m_pNext = job;
    } else if (slot->m_pCurrent != 0) {
        slot->m_pCurrent->Cancel();
        slot->m_pNext = job;
    } else {
        slot->m_pCurrent = job;
        Scheduler::GetInstance()->Queue(job, false);
    }
}

// StationManager::OnStationRemoved -- the job that disconnects a station. The name is invented.
StationJob *StationManager::OnStationRemoved(Station *station)
{
    StationJob *job = FindLast(station->GetHandle());
    if (job != 0 && job->GetStationState() == STATE_JOINED) {
        return job;
    }
    job = new (L"StationManager.cpp", 0x11a) JobDisconnectStation(station);
    AddJob(job);
    return job;
}

// StationManager::GetState -- how this station stands to another one. Connects them if need be. Invented name.
StationManager::Relation StationManager::GetState(DOHandle station)
{
    ComponentUse use(this, 0);
    if (!use.IsValid() || !MayReach(station)) {
        return STATE_LEFT;
    }
    if (station == GetLocalStation()) {
        return STATE_JOINED;
    }
    if (GetConnectionState(station) == STATE_JOINING) {
        if (GetJob(station) == 0) {
            return STATE_JOINED;
        }
        return STATE_JOINING;
    }
    StationRef reference(station);
    if (reference.IsValid() && (reference.GetObject()->GetState() == StationState::Leaving
            || reference.GetObject()->GetState() == StationState::LeavingOnFault)) {
        return STATE_LEFT;
    }
    AddJob(new (L"StationManager.cpp", 0x152) JobConnectStation(station));
    return STATE_JOINING;
}

// StationManager::GetURLs -- the addresses of a station. The name is invented.
bool StationManager::GetURLs(DOHandle station, List<StationURL> *urls)
{
    URLMap::iterator i = m_urls.find(station);
    if (i == m_urls.end()) {
        return false;
    }
    *urls = (*i).second;
    return true;
}

// StationManager::~StationManager -- nothing of its own.
StationManager::~StationManager()
{
}

// StationManager::Trace -- nothing to show. The name is invented.
void StationManager::Trace() const
{
}

// StationManager::GetType -- the name of the class. The name of the function is invented.
const wchar_t *StationManager::GetType() const
{
    return L"StationManager";
}

// StationManager::IsAKindOf -- compares the addresses of the texts. The name is invented.
bool StationManager::IsAKindOf(const wchar_t *type) const
{
    return type == L"StationManager" || SystemComponent::IsAKindOf(type);
}

// StationManager::StationManager -- a manager that knows no station. Its own text gives the name.
StationManager::StationManager()
    : SystemComponent(L"StationManager")
{
    Initialize();
    m_pInitialEndPoint = 0;
}

// StationManager::SetURLs -- remembers the addresses of a station. The name is invented.
void StationManager::SetURLs(DOHandle station, const List<StationURL> &urls)
{
    m_urls[station] = urls;
}

// StationManager::ReadStations -- takes the addresses of all stations from a message. The name is invented.
bool StationManager::ReadStations(Message *message)
{
    unsigned short count;
    *message >> count;
    for (unsigned short i = 0; i < count; i++) {
        DOHandle station;
        List<StationURL> urls;
        *message >> station;
        ReadURLs(*message, urls);
        SetURLs(station, urls);
    }
    return true;
}

} // namespace Quazal
