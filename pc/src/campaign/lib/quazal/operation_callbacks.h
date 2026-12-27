// operation_callbacks.h -- who is asked and told about the operations of duplicated objects
#ifndef CAMPAIGN_QUAZAL_OPERATION_CALLBACKS_H
#define CAMPAIGN_QUAZAL_OPERATION_CALLBACKS_H

#include "instance_table.h"
#include "list.h"
#include "object_operation.h"

namespace Quazal {

// Somebody who wants to know about operations. The names are invented.
class OperationCallback : public RootObject {
public:
    virtual ~OperationCallback();                                                       // slot 0
    virtual void Call(Operation *operation) = 0;                                        // slot 1

    int m_priority;                 // +0x04
};

// The callbacks and the operations that go on at the moment. The names are invented.
class OperationCallbacks {
public:
    // The order of the callbacks. The object itself comes at 0.
    enum {
        BEFORE_FIRST = -0x400,
        BEFORE_LAST = -0x201,
        EXECUTE_FIRST = -0x1ff,
        EXECUTE_LAST = -1,
        DONE_FIRST = 1,
        DONE_LAST = 0x1ff,
        AFTER_FIRST = 0x201,
        AFTER_LAST = 0x400
    };

    OperationCallbacks();                                                               // 0x4b9cc0
    ~OperationCallbacks();                                                              // 0x4b9b00

    Operation *GetCurrent();                                                            // 0x4b9960
    void TraceAll(unsigned int kinds);                                                  // 0x4b9980
    void Call(int first, int last, Operation *operation);                               // 0x4b99b0
    bool Remove(OperationCallback *callback);                                           // 0x4b9b50
    void End(Operation *operation);                                                     // 0x4b9bb0
    void Leave(Operation *operation);                                                   // 0x4b9c70
    void Add(OperationCallback *callback);                                              // 0x4b9e00
    void Enter(Operation *operation);                                                   // 0x4b9e50

    // Begin -- notes that an operation goes on. The name is invented.
    void Begin(Operation *operation) { m_operations.push_back(operation); }             // 0x486b10

private:
    List<OperationCallback *> m_callbacks;      // +0x00: by priority
    List<Operation *> m_operations;             // +0x10
};

// Lets the program refuse operations. The names are invented.
class OperationFilter : public InstanceControl {
public:
    // Decides about an operation, or hears that it has been refused. The names are invented.
    typedef bool (__cdecl *Decision)(Operation *operation);
    typedef void (__cdecl *Notice)(Operation *operation);

    OperationFilter();                                                                  // 0x4bd300
    virtual ~OperationFilter();                                                         // slot 0: 0x4bd320

    static OperationFilter *GetInstance();                                              // 0x4bd420

    void SetDecision(Decision decision);                                                // 0x4bd330
    void SetNotice(Notice notice);                                                      // 0x4bd340
    bool Decide(Operation *operation);                                                  // 0x4bd350
    bool Accepts(Operation *operation);                                                 // 0x4bd3d0

private:
    Decision m_decision;            // +0x14
    Notice m_notice;                // +0x18
    bool m_bLocalOnly;              // +0x1c: guess, only operations of this station are looked at
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OPERATION_CALLBACKS_H
