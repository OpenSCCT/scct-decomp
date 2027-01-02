// awaited_calls.cpp -- the calls whose answers are awaited, from CallRegister.cpp
#include "call_register.h"
#include "job_scheduler.h"
#include "obj_dup_protocol.h"
#include "periodic_job.h"

namespace Quazal {

// CallTable::GetNext -- the call with the lowest number above another one, or 0. The name is invented.
DOCallContext *CallTable::GetNext(unsigned short id)
{
    CallMap::iterator i = m_calls.upper_bound(id);
    if (i != m_calls.end()) {
        return (*i).second;
    }
    return 0;
}

// CallTable::Clear -- takes all calls out. The name is invented.
void CallTable::Clear()
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    while (!m_calls.empty()) {
        Remove((*m_calls.begin()).second);
    }
}

// CallIterator::First -- goes to the first call. The name is invented.
void CallIterator::First()
{
    DOCallContext *call = 0;
    if (m_pTable != 0) {
        ScopedLock lock(Scheduler::GetDispatchLock());
        call = m_pTable->GetFirst();
        if (call != 0) {
            call->AddReference();
        }
    }
    SetCall(call);
    if (call != 0) {
        call->ReleaseReference();
    }
}

// CallIterator::Next -- goes to the next call. The name is invented.
void CallIterator::Next()
{
    if (m_pCall != 0) {
        DOCallContext *call;
        {
            ScopedLock lock(Scheduler::GetDispatchLock());
            call = m_pTable->GetNext(m_pCall->GetId());
            if (call != 0) {
                call->AddReference();
            }
        }
        SetCall(call);
        if (call != 0) {
            call->ReleaseReference();
        }
    }
}

// CallTable::GetNewId -- a number that no call has. The name is invented.
unsigned short CallTable::GetNewId()
{
    unsigned short id = m_nextId;
    do {
        m_nextId++;
    } while (m_nextId == 0 || Get(m_nextId) != 0);
    return id;
}

// CallIterator::operator++ -- goes to the next call.
CallIterator &CallIterator::operator++(int)
{
    Next();
    return *this;
}

// CallRegister::NotifyAll -- passes a value to all calls. The name is invented.
void CallRegister::NotifyAll(int value)
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        call.Get()->unk_slot_8(value);
        call.Next();
    }
}

// CallRegister::CancelCallToStation -- gives up the calls to a station that has left.
void CallRegister::CancelCallToStation(DOHandle station)
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        if (call.Get()->GetStation() == station) {
            call.Get()->OnStationLost();
        }
        call.Next();
    }
}

// CallRegister::QueueCancelCallToStation -- has a job give up the calls to a station. The name is invented.
void CallRegister::QueueCancelCallToStation(DOHandle station)
{
    Job *job = new (L"CallRegister.cpp", 0x73) MethodJob<CallRegister, DOHandle>(
        L"CallRegister::CancelCallToStation", this, &CallRegister::CancelCallToStation, station);
    Scheduler::GetInstance()->Queue(job, false);
}

// CallRegister::Cancel -- ends all calls because this station leaves. The name is invented.
void CallRegister::Cancel()
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        call.Get()->End(CallContext::CallFailure, RESULT_LOCAL_STATION_LEAVING);
        call.Next();
    }
}

// CallRegister::EndExpiredCalls -- ends the calls that have waited too long. The name is invented.
void CallRegister::EndExpiredCalls()
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        if (call.Get()->GetState() == CallContext::CallInProgress && call.Get()->IsLate()) {
            call.Get()->End(CallContext::CallFailure, RESULT_CALL_TIMEOUT);
        }
        call.Next();
    }
}

// CallRegister::EndFetches -- ends the calls that wait for a copy of an object. The name is invented.
void CallRegister::EndFetches(DOHandle object, ResultCode code)
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        if (call.Get()->GetKind() == DOCallContext::KIND_FETCH && call.Get()->GetTarget() == object) {
            DOCallContext::Response response;
            response.code = code;
            call.Get()->ProcessResponse(response);
        }
        call.Next();
    }
}

// CallRegister::EndMigrations -- whether a call waits for a copy of an object. The name is a guess.
bool CallRegister::EndMigrations(DOHandle object, DOHandle station)
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        if (call.Get()->GetKind() == DOCallContext::KIND_FETCH
            && call.Get()->GetState() == CallContext::CallInProgress && call.Get()->GetTarget() == object) {
            if (station == DOHandle(0) || call.Get()->GetStation() == station) {
                return true;
            }
        }
        call.Next();
    }
    return false;
}

// CallRegister::HasMigration -- whether an object is about to move to a station, or to any. The name is
// invented.
bool CallRegister::HasMigration(DOHandle object, DOHandle station)
{
    CallIterator call(this);
    while (!call.IsAtEnd()) {
        if (call.Get()->GetKind() == DOCallContext::KIND_MIGRATION
            && call.Get()->GetState() == CallContext::CallInProgress && call.Get()->GetTarget() == object) {
            if (station == DOHandle(0)) {
                return true;
            }
            if (call.Get()->GetStation() == station) {
                return true;
            }
        }
        call.Next();
    }
    return false;
}

// CallRegister::CheckExpiredCalls -- ends the calls that have waited too long.
void CallRegister::CheckExpiredCalls(int)
{
    EndExpiredCalls();
}

// CallTable::Remove -- takes a call out. The name is invented.
void CallTable::Remove(DOCallContext *context)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    CallMap::iterator i = m_calls.find(context->GetId());
    m_calls.erase(i);
    context->ReleaseReference();
}

// CallRegister::StartJob -- starts the job that looks for calls that have waited too long. The name is
// invented.
void CallRegister::StartJob()
{
    m_pJob = new (L"CallRegister.cpp", 0x2c) PeriodicMethodJob<CallRegister, int>(
        L"CallRegister::CheckExpiredCalls", this, &CallRegister::CheckExpiredCalls, 0);
    m_pJob->SetPeriod(100);
    m_pJob->AddReference();
    Scheduler::GetInstance()->Queue(m_pJob, false);
}

// CallRegister::Remove -- takes a call out and takes its number away.
void CallRegister::Remove(DOCallContext *context)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    CallTable::Remove(context);
    context->SetId(0);
}

// CallTable::Add -- puts a call in. The name is invented.
void CallTable::Add(DOCallContext *context)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    context->AddReference();
    m_calls[context->GetId()] = context;
}

// CallRegister::Add -- gives a call a number and puts it in.
void CallRegister::Add(DOCallContext *context)
{
    ScopedLock lock(Scheduler::GetDispatchLock());
    unsigned short id = GetNewId();
    context->SetId(id);
    CallTable::Add(context);
}

// CallRegister::CallRegister -- starts without a job.
CallRegister::CallRegister()
    : m_pJob(0)
{
}

// CallRegister::~CallRegister -- takes all calls out.
CallRegister::~CallRegister()
{
    Clear();
}

} // namespace Quazal
