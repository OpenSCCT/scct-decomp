// call_register.h -- the calls whose answers are awaited, from CallRegister.cpp
#ifndef CAMPAIGN_QUAZAL_CALL_REGISTER_H
#define CAMPAIGN_QUAZAL_CALL_REGISTER_H

#include <map>

#include "do_call_context.h"
#include "mem_allocator.h"

namespace Quazal {

class PeriodicJob;

// Calls by their numbers. The names are invented.
class CallTable : public RootObject {
public:
    CallTable() : m_nextId(1) {}
    virtual ~CallTable() {}                                                             // slot 0: 0x4a7280
    virtual void Add(DOCallContext *context);                                           // slot 1: 0x4a70a0
    virtual void Remove(DOCallContext *context);                                        // slot 2: 0x4a6b10

    // Get -- the call with this number, or 0. The name is invented.
    DOCallContext *Get(unsigned short id)                                               // 0x4a6010
    {
        CallMap::iterator i = m_calls.find(id);
        if (i != m_calls.end()) {
            return (*i).second;
        }
        return 0;
    }
    // GetFirst -- the call with the lowest number, or 0. The name is invented.
    DOCallContext *GetFirst()
    {
        CallMap::iterator i = m_calls.begin();
        if (i != m_calls.end()) {
            return (*i).second;
        }
        return 0;
    }
    DOCallContext *GetNext(unsigned short id);                                          // 0x4a5f50
    DOCallContext *Find(unsigned short id);                                             // 0x4a9e40
    void Clear();                                                                       // 0x4a5fa0
    unsigned short GetNewId();                                                          // 0x4a61b0

private:
    typedef std::map<unsigned short, DOCallContext *, std::less<unsigned short>,
        MemAllocator<std::pair<const unsigned short, DOCallContext *> > > CallMap;

    CallMap m_calls;                // +0x04
    unsigned short m_nextId;        // +0x10
};

// Goes through the calls of a table. The names are invented.
class CallIterator {
public:
    CallIterator(CallTable *table) : m_pTable(table), m_pCall(0) { First(); }           // 0x4a6200
    ~CallIterator()                                                                     // 0x4a54f0
    {
        if (m_pCall != 0) {
            m_pCall->ReleaseReference();
        }
    }

    void First();                                                                       // 0x4a6040
    void Next();                                                                        // 0x4a60e0
    CallIterator &operator++(int);                                                      // 0x4a6220
    bool IsAtEnd() const { return m_pCall == 0; }                                  // 0x4a5510
    DOCallContext *Get() const { return m_pCall; }                                 // 0x4a5500

private:
    // SetCall -- holds on to another call. The name is invented.
    void SetCall(DOCallContext *call)                                                   // 0x4a57a0
    {
        if (call != 0) {
            call->AddReference();
        }
        if (m_pCall != 0) {
            m_pCall->ReleaseReference();
        }
        m_pCall = call;
    }

    CallTable *m_pTable;            // +0x00
    DOCallContext *m_pCall;         // +0x04
};

// CallRegister.cpp and the names of its jobs name the class. The other names are invented.
class CallRegister : public CallTable {
public:
    CallRegister();                                                                     // 0x4a72e0
    virtual ~CallRegister();                                                            // slot 0: 0x4a7330
    virtual void Add(DOCallContext *context);                                           // slot 1: 0x4a7190
    virtual void Remove(DOCallContext *context);                                        // slot 2: 0x4a6d80

    static CallRegister *GetInstance();                                                 // 0x4a5460

    void StartJob();                                                                    // 0x4a6ca0: invented name
    void StopJob();                                                                     // 0x4a5470: invented name
    void NotifyAll(int value);                                                          // 0x4a6230: invented name
    void CancelCallToStation(DOHandle station);                                         // 0x4a6280
    void QueueCancelCallToStation(DOHandle station);                                    // 0x4a62d0
    void Cancel();                                                                      // 0x4a63a0: invented name
    void CheckExpiredCalls(int);                                                        // 0x4a6b00
    void EndExpiredCalls();                                                             // 0x4a63e0: invented name
    void EndFetches(DOHandle object, ResultCode code);                                  // 0x4a6440
    bool EndMigrations(DOHandle station, DOHandle object);                              // 0x4a64b0
    bool HasMigration(DOHandle object, DOHandle station);                               // 0x4a6540

private:
    PeriodicJob *m_pJob;            // +0x14: looks for calls that have waited too long
    unsigned int unk_18;            // +0x18
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_CALL_REGISTER_H
