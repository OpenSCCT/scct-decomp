// class_id_switch.cpp -- objects that are prepared with the library and that may take the next class number
#include "root_object.h"

namespace Quazal {

// The numbers of the classes. The names are invented.
extern unsigned int g_nextClassId;                                                      // 0x111cd80c
extern unsigned int g_lastClassId;                                                      // 0x111cd810, guess

// VIEW: all of Switch, to be joined with composed_objects.cpp. The names are invented.
class Switch : public RootObject {
public:
    Switch(bool on);                                                                    // 0x4c48e0
    virtual ~Switch() {}                                                                // slot 0
    virtual void Prepare() = 0;                                                         // slot 1

    void Register();                                                                    // 0x4c4910
    void Use();                                                                         // 0x4c4940
    static void UseAll();                                                               // 0x4c49a0
    static void EndUseOfAll();                                                          // 0x4c49f0

private:
    unsigned int m_count;           // +0x04
    bool m_bKnown;                  // +0x08
    Switch *m_pNext;                // +0x0c
    bool m_bOn;                     // +0x10

    static Switch *s_first;         // 0x1131b27c
};

// Switch::Switch -- nobody uses it yet. The name is invented.
Switch::Switch(bool on)
{
    m_bOn = on;
    m_bKnown = false;
    m_count = 0;
    m_pNext = 0;
}

// Switch::Register -- puts the object in front of the list, once. The name is invented.
void Switch::Register()
{
    if (!m_bKnown) {
        m_pNext = s_first;
        s_first = this;
        m_bKnown = true;
    }
}

// Switch::Use -- prepares the object for its first user. The name is invented.
void Switch::Use()
{
    m_count++;
    if (m_count == 1) {
        Prepare();
        if (m_bOn) {
            g_lastClassId = g_nextClassId;
        }
    }
}

// Switch::UseAll -- one more user for each object of the list. The name is invented.
void Switch::UseAll()
{
    for (Switch *item = s_first; item != 0; item = item->m_pNext) {
        item->Use();
    }
}

// Switch::EndUseOfAll -- one user less for each object of the list. The name is invented.
void Switch::EndUseOfAll()
{
    for (Switch *item = s_first; item != 0; item = item->m_pNext) {
        item->m_count--;
    }
}

} // namespace Quazal
