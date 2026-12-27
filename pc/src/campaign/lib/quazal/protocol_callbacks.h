// protocol_callbacks.h -- the protocols that a program adds to those of the library
#ifndef CAMPAIGN_QUAZAL_PROTOCOL_CALLBACKS_H
#define CAMPAIGN_QUAZAL_PROTOCOL_CALLBACKS_H

#include "end_point.h"
#include "message.h"
#include "object_operation.h"
#include "operation_callbacks.h"
#include "result.h"

namespace Quazal {

// The work on a call of a protocol. The names are invented.
class ProtocolOperation : public Operation {
public:
    ProtocolOperation();                                                                // 0x4d5d10
    virtual ~ProtocolOperation();                                                       // slot 0
    virtual int GetKind();                                                              // slot 1
    virtual const wchar_t *GetName();                                                   // slot 2
    virtual void Trace();                                                               // slot 3
    virtual void TraceDetails(int event, unsigned int kinds);                           // slot 4

    void Postpone(unsigned int duration);                                               // 0x4d5c90
    void Begin();                                                                       // 0x4d5ca0
    void unk_4d5ce0(const DOHandle &handle);                                            // 0x4d5ce0
    const DOHandle &unk_4d5cf0() const;                                                 // 0x4d5cf0
    unsigned int GetDispatchCount() const;                                              // 0x4d5d00

    bool IsPostponed() const { return m_bPostponed; }                                   // 0x4d6fc0
    unsigned int GetPostponement() const { return m_postponement; }
    Result GetResult() const { return m_result; }                                       // 0x4d6fd0
    void SetResult(Result result) { m_result = result; }                                // 0x4d6ff0

private:
    unsigned int m_dispatchCount;   // +0x10
    bool m_bPostponed;              // +0x14
    DOHandle unk_18;                // +0x18
    unsigned int m_postponement;    // +0x1c
    Result m_result;                // +0x20
};

// Notes a protocol's operation for the length of a block. The names are invented.
class ProtocolScope {
public:
    ProtocolScope(OperationCallbacks *callbacks, ProtocolOperation *operation)         // 0x4a7540
    {
        m_pCallbacks = callbacks;
        m_pOperation = operation;
        m_pOperation->Begin();
        m_pCallbacks->Enter(m_pOperation);
    }
    ~ProtocolScope() { m_pCallbacks->Leave(m_pOperation); }                              // 0x4a7570

private:
    OperationCallbacks *m_pCallbacks;       // +0x00
    ProtocolOperation *m_pOperation;        // +0x04
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_PROTOCOL_CALLBACKS_H
