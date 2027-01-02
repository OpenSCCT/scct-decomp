// session_state.cpp -- how far the session is, for everybody in the program
#include "object_operation.h"
#include "pseudo_global_variable.h"
#include "session_definition.h"

namespace Quazal {

// VIEW: PseudoGlobalVariable<int> with the function that changes it, to be joined with pseudo_global_variable.h
class SessionPhaseVariable : public PseudoGlobalVariableRoot {
public:
    virtual void AllocateContexts();
    virtual void FreeContexts();
    virtual void ResetContext(unsigned int context);

    // Get -- the value in the current context.
    int &Get()
    {
        unsigned int context = Context::GetCurrent();
        if (context == 0) {
            return m_value;
        }
        return m_values[context];
    }

    // Set -- changes the value in the current context. The name is invented.
    void Set(int value)
    {
        unsigned int context = Context::GetCurrent();
        if (context == 0) {
            m_value = value;
        } else {
            m_values[context] = value;
        }
    }

private:
    int *m_values;                  // +0x08: one for each context
    int m_value;                    // +0x0c: used in context 0
    int m_default;                  // +0x10
};

// The state that GetSessionPhase gives. The name is invented.
extern SessionPhaseVariable g_sessionPhase;                                             // 0x1131b1cc

// VIEW: the other functions of SessionState, to be joined with session_definition.h
class SessionStateSetter : public SessionState {
public:
    void Set(unsigned char state);                                                      // 0x4b4a20
};

// GetSessionPhase -- how far this station is with the session. The name is invented.
int GetSessionPhase()
{
    return g_sessionPhase.Get();
}

// SessionState::SessionState -- a session that has not begun. The name is invented.
SessionState::SessionState()
{
    m_state = 0;
    g_sessionPhase.Set(0);
}

// SessionState::Set -- changes the state. The name is invented.
void SessionStateSetter::Set(unsigned char state)
{
    m_state = state;
    g_sessionPhase.Set(state);
}

// SessionState::AfterOperation -- takes the state over that has come from another station. The name is invented.
void SessionState::AfterOperation(Operation *operation)
{
    if (operation->GetKind() == Operation::KIND_UPDATE_DATA_SET
        || operation->GetKind() == Operation::KIND_ADD_TO_STORE) {
        g_sessionPhase.Set(m_state);
    }
}

} // namespace Quazal
