// system_component.h -- a part of the library that is started and stopped, from SystemComponent.cpp
#ifndef CAMPAIGN_QUAZAL_SYSTEM_COMPONENT_H
#define CAMPAIGN_QUAZAL_SYSTEM_COMPONENT_H

#include "quazal_string.h"
#include "reference_counted.h"
#include "result.h"

namespace Quazal {

// Its own text gives the name of the class. The texts of its wait loops name TestState, WaitForReadyState and
// WaitForTerminatedState, the names of the states are in a table of texts. The other names are invented.
class SystemComponent : public ReferenceCounted {
public:
    enum State {
        Uninitialized = 1,
        Initializing = 2,
        Ready = 4,
        ReadyInUse = 8,
        Terminating = 0x10,
        TerminatingInUse = 0x20,
        Terminated = 0x40,
        Faulty = 0x80,
        Unknown = 0x100
    };

    SystemComponent(const String &name);                                                // 0x4ad620
    virtual ~SystemComponent();                                                         // slot 0
    virtual const wchar_t *GetType() const;                                             // slot 3: 0x4ad650
    virtual bool IsAKindOf(const wchar_t *type) const                                   // slot 4: 0x4ad660
    {
        return type == L"SystemComponent";
    }
    virtual void Trace() const = 0;                                                     // slot 5
    virtual void TraceStatus(int kind);                                                  // slot 6: 0x4ad680
    virtual void OnStateChange(State state);                                            // slot 7: 0x4ad690
    virtual State BeforeInitialize();                                                   // slot 8: 0x4ad6a0
    virtual State BeforeTerminate();                                                    // slot 9: 0x4ad6b0
    virtual bool BeginInitialization();                                                 // slot 10: 0x4ad6c0
    virtual bool EndInitialization();                                                   // slot 11: 0x4ad6d0
    virtual bool BeginTermination();                                                    // slot 12: 0x4ad6e0
    virtual bool EndTermination();                                                      // slot 13: 0x4ad6f0
    virtual bool IsValidTransition(State state) const;                                  // slot 14: 0x4ad9b0
    virtual bool IsReady() const;                                                       // slot 15: 0x4adb70
    virtual State TestState();                                                          // slot 16: 0x4ad700
    virtual void DoWork();                                                              // slot 17: 0x4ad710

    State GetState() const { return m_state; }                                          // 0x4ad600
    bool IsUsable() const { return m_state == Ready || m_state == ReadyInUse; }         // 0x4b50a0: invented name
    bool IsFaulty() const { return m_state == Faulty; }                                 // 0x4b50c0: invented name
    unsigned int GetUseCount() const;                                                   // 0x4ad610
    void SetName(const String &name);                                                   // 0x4ad720
    static const wchar_t *GetStateName(State state);                                    // 0x4ad730
    bool SetState(State state, bool force);                                             // 0x4ad8c0
    void SetParent(SystemComponent *parent);                                            // 0x4ad900
    bool Use(int unread);                                                               // 0x4ad920
    void EndUse(int unread);                                                            // 0x4ad960
    void LogStatus(int kind);                                                           // 0x4adb90
    State Initialize();                                                                 // 0x4adbc0
    State Terminate();                                                                  // 0x4adce0
    Result WaitForTerminatedState(unsigned int milliseconds);                           // 0x4adf10
    Result WaitForReadyState(unsigned int milliseconds);                                // 0x4ae130

protected:
    String m_name;                  // +0x08

private:
    State m_state;                  // +0x0c
    unsigned int m_useCount;        // +0x10
    SystemComponent *m_pParent;     // +0x14: guess
};

// Uses a component for the length of a block. The names are invented.
class ComponentUse {
public:
    ComponentUse(SystemComponent *component, int unread);                               // 0x4ade20
    ~ComponentUse();                                                                    // 0x4ade80

    // IsValid -- whether the component could be used.
    bool IsValid() const { return m_bUsed; }

private:
    SystemComponent *m_pComponent;  // +0x00
    int unk_04;                     // +0x04
    bool m_bUsed;                   // +0x08
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_SYSTEM_COMPONENT_H
