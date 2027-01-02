// operation_callbacks.cpp -- who is asked and told about the operations of duplicated objects
#include "operation_callbacks.h"

namespace Quazal {

// OperationCallbacks::GetCurrent -- the operation that has begun last, or 0. The name is invented.
Operation *OperationCallbacks::GetCurrent()
{
    if (m_operations.size() == 0) {
        return 0;
    }
    return m_operations.back();
}

// OperationCallbacks::TraceAll -- writes all operations that go on to the trace log. The name is invented.
void OperationCallbacks::TraceAll(unsigned int kinds)
{
    List<Operation *>::iterator i = m_operations.begin();
    while (i != m_operations.end()) {
        (*i)->TraceNow(kinds);
        ++i;
    }
}

// OperationCallbacks::Call -- calls everybody whose number lies in the range. The name is invented.
void OperationCallbacks::Call(int first, int last, Operation *operation)
{
    List<OperationCallback *>::iterator i = m_callbacks.begin();
    while (i != m_callbacks.end()) {
        OperationCallback *callback = *i;
        if (callback->m_priority >= first) {
            if (callback->m_priority > last) {
                return;
            }
            callback->Call(operation);
        }
        ++i;
    }
}

// OperationCallbacks::Remove -- forgets a callback. The name is invented.
bool OperationCallbacks::Remove(OperationCallback *callback)
{
    List<OperationCallback *>::iterator i = m_callbacks.begin();
    while (i != m_callbacks.end()) {
        if (*i == callback) {
            m_callbacks.erase(i);
            return true;
        }
        ++i;
    }
    return false;
}

// OperationCallbacks::End -- notes that the last operation is over. The name is invented.
void OperationCallbacks::End(Operation *operation)
{
    m_operations.pop_back();
}

// OperationCallbacks::Leave -- calls everybody who comes after the work and forgets the operation. The name is
// invented.
void OperationCallbacks::Leave(Operation *operation)
{
    Call(DONE_FIRST, AFTER_LAST, operation);
    End(operation);
}

// OperationCallbacks::Add -- puts a callback behind those with a lower or the same number. The name is invented.
void OperationCallbacks::Add(OperationCallback *callback)
{
    List<OperationCallback *>::iterator i = m_callbacks.begin();
    while (i != m_callbacks.end()) {
        if ((*i)->m_priority > callback->m_priority) {
            m_callbacks.insert(i, callback);
            return;
        }
        ++i;
    }
    m_callbacks.insert(i, callback);
}

// OperationCallbacks::Enter -- notes an operation and calls everybody who comes before the work. The name is
// invented.
void OperationCallbacks::Enter(Operation *operation)
{
    Begin(operation);
    Call(BEFORE_FIRST, EXECUTE_LAST, operation);
}

} // namespace Quazal
