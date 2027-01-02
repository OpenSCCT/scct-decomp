// call_context_register.cpp -- the calls of a context by their numbers
#include <map>

#include "call_context.h"
#include "list.h"
#include "mem_allocator.h"

namespace Quazal {

// VIEW: the members of CallContextRegister, to be joined with call_context.h. The names are invented.
class CallContextTable : public CallContextRegister {
public:
    CallContextTable() : m_nextId(1) {}                                                 // 0x4c6990

    unsigned int Register(CallContext *context);                                        // 0x4c6880
    CallContext *Find(unsigned int id);                                                 // 0x4c5cc0
    void CancelCallsTo(unsigned int station);                                           // 0x4c6670

private:
    typedef std::map<unsigned int, CallContext *, std::less<unsigned int>,
        MemAllocator<std::pair<const unsigned int, CallContext *> > > CallMap;

    CallMap m_calls;                // +0x00
    unsigned int m_nextId;          // +0x0c
};

// VIEW: what the register reads in a call to another station, to be joined with do_call_context.h
class StationCall {
public:
    bool IsTo(unsigned int station) const { return m_station == station; }

private:
    unsigned int unk_00[21];
    unsigned int m_station;         // +0x54
};

// CallContextTable::Find -- the call with this number, or 0. The name is invented.
CallContext *CallContextTable::Find(unsigned int id)
{
    CallMap::iterator i = m_calls.find(id);
    if (i == m_calls.end()) {
        return 0;
    }
    return i->second;
}

// CallContextTable::CancelCallsTo -- lets the calls to a station fail that has gone. The name is invented.
void CallContextTable::CancelCallsTo(unsigned int station)
{
    if (station != 0) {
        List<CallContext *> calls;
        CallMap::iterator i = m_calls.begin();
        while (i != m_calls.end()) {
            if (i->second->GetState() == CallContext::CallInProgress && ((StationCall *)i->second)->IsTo(station)) {
                calls.push_back(i->second);
            }
            ++i;
        }
        List<CallContext *>::iterator j = calls.begin();
        while (j != calls.end()) {
            (*j)->SetState(CallContext::CallFailure, Result((ResultCode)0x80010004), true);
            ++j;
        }
    }
}

// CallContextTable::Register -- gives the next number to a call. The name is invented.
unsigned int CallContextTable::Register(CallContext *context)
{
    unsigned int id = m_nextId++;
    m_calls[id] = context;
    return id;
}

// MakeCallContextRegister -- an empty register. The name is invented.
CallContextRegister *MakeCallContextRegister()
{
    return new CallContextTable;
}

} // namespace Quazal
