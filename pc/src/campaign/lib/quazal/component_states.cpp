// component_states.cpp -- the parts of the library that are started and stopped, from SystemComponent.cpp
#include "job_scheduler.h"
#include "last_error.h"
#include "log.h"
#include "system_component.h"
#include "timeout.h"

namespace Quazal {

// SystemComponent::GetUseCount -- how many use the component. The name is invented.
unsigned int SystemComponent::GetUseCount() const
{
    return m_useCount;
}

// SystemComponent::SystemComponent -- a component that has not been started.
SystemComponent::SystemComponent(const String &name)
    : m_name(name)
{
    m_useCount = 0;
    m_pParent = 0;
    m_state = Uninitialized;
}

// SystemComponent::GetType -- the name of the class. The name is invented.
const wchar_t *SystemComponent::GetType() const
{
    return L"SystemComponent";
}

// SystemComponent::TraceStatus -- does nothing here. The name is invented.
void SystemComponent::TraceStatus(int)
{
}

// SystemComponent::OnStateChange -- does nothing here. The name is invented.
void SystemComponent::OnStateChange(State)
{
}

// SystemComponent::BeforeInitialize -- the name is invented.
SystemComponent::State SystemComponent::BeforeInitialize()
{
    return TestState();
}

// SystemComponent::BeforeTerminate -- the name is invented.
SystemComponent::State SystemComponent::BeforeTerminate()
{
    return TestState();
}

// SystemComponent::BeginInitialization -- has nothing to do here. The name is invented.
bool SystemComponent::BeginInitialization()
{
    return true;
}

// SystemComponent::EndInitialization -- has nothing to do here. The name is invented.
bool SystemComponent::EndInitialization()
{
    return true;
}

// SystemComponent::BeginTermination -- has nothing to do here. The name is invented.
bool SystemComponent::BeginTermination()
{
    return true;
}

// SystemComponent::EndTermination -- has nothing to do here. The name is invented.
bool SystemComponent::EndTermination()
{
    return true;
}

// SystemComponent::TestState -- looks at the state. The text of a wait loop names it.
SystemComponent::State SystemComponent::TestState()
{
    return m_state;
}

// SystemComponent::DoWork -- has nothing to do here. The name is invented.
void SystemComponent::DoWork()
{
}

// SystemComponent::SetName -- the name is invented.
void SystemComponent::SetName(const String &name)
{
    m_name = name;
}

// SystemComponent::GetStateName -- a state as text. The name is invented.
const wchar_t *SystemComponent::GetStateName(State state)
{
    switch (state) {
    case Uninitialized:
        return L"Uninitialized";
    case Initializing:
        return L"Initializing";
    case Ready:
        return L"Ready";
    case ReadyInUse:
        return L"ReadyInUse";
    case TerminatingInUse:
        return L"TerminatingInUse";
    case Terminating:
        return L"Terminating";
    case Terminated:
        return L"Terminated";
    case Faulty:
        return L"Faulty";
    case Unknown:
        return L"Unknown";
    default:
        return L"Invalid";
    }
}

// SystemComponent::SetState -- goes to another state. The name is invented.
bool SystemComponent::SetState(State state, bool force)
{
    if (!force && !IsValidTransition(state)) {
        return false;
    }
    OnStateChange(state);
    m_state = state;
    return true;
}

// SystemComponent::SetParent -- the name is a guess.
void SystemComponent::SetParent(SystemComponent *parent)
{
    if (m_pParent != 0) {
        m_pParent = 0;
    }
    if (parent != 0) {
        m_pParent = parent;
    }
}

// SystemComponent::Use -- one more uses the component. The name is invented.
bool SystemComponent::Use(int)
{
    if (IsReady()) {
        if (m_state == Ready) {
            SetState(ReadyInUse, false);
        }
        ++m_useCount;
        return true;
    }
    return false;
}

// SystemComponent::EndUse -- one less uses the component. The name is invented.
void SystemComponent::EndUse(int)
{
    if (--m_useCount == 0) {
        if (m_state == ReadyInUse) {
            SetState(Ready, false);
        } else {
            SetState(Terminating, false);
        }
    }
}

// SystemComponent::IsValidTransition -- whether the component may go to another state. The name is invented.
bool SystemComponent::IsValidTransition(State state) const
{
    if (state == Faulty) {
        return true;
    }
    if (state == Unknown) {
        return true;
    }
    switch (m_state) {
    case Uninitialized:
        return state == Initializing || state == Terminating || state == Terminated;
    case Initializing:
        return state == Ready;
    case Ready:
        return state == ReadyInUse || state == Terminating;
    case ReadyInUse:
        return state == Ready || state == TerminatingInUse;
    case TerminatingInUse:
        return m_useCount == 0 && state == Terminating;
    case Terminating:
        return state == Terminated;
    case Terminated:
        return state == Uninitialized || state == Initializing;
    case Unknown:
    case Faulty:
        return true;
    default:
        return false;
    }
}

// SystemComponent::IsReady -- whether the component can be used. The name is invented.
bool SystemComponent::IsReady() const
{
    return m_state == Ready || m_state == ReadyInUse;
}

// SystemComponent::LogStatus -- writes the component to the log. The name is invented.
void SystemComponent::LogStatus(int kind)
{
    TraceIndent indent(2);
    TraceStatus(kind);
}

// SystemComponent::Initialize -- starts the component or looks how far the start is. The name is invented.
SystemComponent::State SystemComponent::Initialize()
{
    BeforeInitialize();
    switch (m_state) {
    case Uninitialized:
    case Terminated:
        SetState(Initializing, false);
        if (BeginInitialization()) {
            SetState(Ready, false);
        }
        break;
    case Initializing:
        if (EndInitialization()) {
            SetState(Ready, false);
        }
        break;
    case Ready:
    case ReadyInUse:
        return m_state;
    default:
        {
            TraceIndent indent(2);
            TraceStatus(1);
        }
        break;
    }
    return m_state;
}

// SystemComponent::Terminate -- stops the component or looks how far the stop is. The name is invented.
SystemComponent::State SystemComponent::Terminate()
{
    BeforeTerminate();
    switch (m_state) {
    case Uninitialized:
    case Initializing:
    case Ready:
    case Unknown:
        SetState(Terminating, false);
        if (BeginTermination()) {
            SetState(Terminated, false);
        }
        break;
    case ReadyInUse:
        SetState(TerminatingInUse, false);
        break;
    case Terminating:
        if (EndTermination()) {
            SetState(Terminated, false);
        }
        break;
    case TerminatingInUse:
        if (m_useCount == 0) {
            SetState(Terminating, false);
            if (BeginTermination()) {
                SetState(Terminated, false);
            }
        }
        break;
    case Terminated:
        return m_state;
    default:
        {
            TraceIndent indent(2);
            TraceStatus(1);
        }
        break;
    }
    return m_state;
}

// SystemComponent::~SystemComponent -- forgets the parent.
SystemComponent::~SystemComponent()
{
    if (m_pParent != 0) {
        m_pParent = 0;
    }
}

// ComponentUse::ComponentUse -- tells the component that somebody needs it.
ComponentUse::ComponentUse(SystemComponent *component, int unread)
    : m_pComponent(component), unk_04(unread)
{
    m_bUsed = m_pComponent->Use(unk_04);
}

// ComponentUse::~ComponentUse -- tells the component that it is not needed any more.
ComponentUse::~ComponentUse()
{
    if (m_bUsed) {
        m_pComponent->EndUse(unk_04);
    }
}

// SystemComponent::WaitForTerminatedState -- waits until the component is stopped. The text of a wait loop names it.
Result SystemComponent::WaitForTerminatedState(unsigned int milliseconds)
{
    Terminate();
    if (milliseconds > 0 && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return Result(RESULT_TIMEOUT);
        }
        Result vResult(RESULT_TIMEOUT);
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        while (!vResult) {
            vResult = WaitForTerminatedState(0);
            if (!timeout.Wait(L"SystemComponent.cpp", 0xf2, L"WaitForTerminatedState(0)")) {
                break;
            }
            Scheduler::DispatchAll(timeout.GetRemaining());
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
            return Result(RESULT_TIMEOUT);
        }
        return vResult;
    }
    Timeout timeout(10, milliseconds);
    timeout.FailWhenExceeded();
    while (TestState() != Terminated && timeout.Wait(L"SystemComponent.cpp", 0xf6, L"TestState()!=Terminated")) {
    }
    if (TestState() == Terminated) {
        return Result(RESULT_SUCCESS);
    }
    return Result(RESULT_TIMEOUT);
}

// SystemComponent::WaitForReadyState -- waits until the component is ready. The text of a wait loop names it.
Result SystemComponent::WaitForReadyState(unsigned int milliseconds)
{
    DoWork();
    if (milliseconds > 0 && !Scheduler::IsWorkedByOthers()) {
        if (Scheduler::GetInstance()->IsDispatching()) {
            SignalError(0, 0, 0xe000001a, 0);
            return Result(RESULT_TIMEOUT);
        }
        Result vResult(RESULT_TIMEOUT);
        Timeout timeout(10, milliseconds);
        timeout.FailWhenExceeded();
        while (!vResult) {
            vResult = WaitForReadyState(0);
            if (!timeout.Wait(L"SystemComponent.cpp", 0x101, L"WaitForReadyState(0)")) {
                break;
            }
            Scheduler::DispatchAll(timeout.GetRemaining());
        }
        if (!vResult) {
            SignalError(0, 0, 0xe000000c, 0);
            return Result(RESULT_TIMEOUT);
        }
        return vResult;
    }
    Timeout timeout(10, milliseconds);
    timeout.FailWhenExceeded();
    while (TestState() != Ready && timeout.Wait(L"SystemComponent.cpp", 0x105, L"TestState()!=Ready")) {
    }
    if (TestState() == Ready) {
        return Result(RESULT_SUCCESS);
    }
    return Result(RESULT_TIMEOUT);
}

} // namespace Quazal
