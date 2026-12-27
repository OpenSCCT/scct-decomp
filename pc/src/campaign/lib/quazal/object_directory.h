// object_directory.h -- the duplicated objects that a station knows, by their numbers
#ifndef CAMPAIGN_QUAZAL_OBJECT_DIRECTORY_H
#define CAMPAIGN_QUAZAL_OBJECT_DIRECTORY_H

#include "duplicated_object.h"
#include "instance_table.h"
#include "root_object.h"

namespace Quazal {

// The second singleton of a context. The names are invented.
class ObjectDirectory : public RootObject {
public:
    static ObjectDirectory *GetInstance()
    {
        InstanceControl *control = InstanceTable::GetControl(InstanceControl::INDEX_OBJECT_DIRECTORY);
        if (control == 0) {
            return 0;
        }
        return (ObjectDirectory *)control->GetInstance();
    }

    ObjectDirectory();                                                                  // 0x4bbce0
    ~ObjectDirectory();                                                                 // 0x4bbd40

    enum Set { SET_MASTERS = 0, SET_COPIES = 1 };

    static void Start();                                                                // 0x4bbd70: invented name
    static void Stop();                                                                 // 0x4bbd80: invented name
    bool IsStarted() const;                                                             // 0x4bbd90: invented name
    unsigned int FindContext();                                                         // 0x4bbdd0: invented name
    void Clear();                                                                       // 0x4bbe20: invented name
    ObjectSet *GetSet(int set);                                                         // 0x4bbfc0: invented name
    ObjectSet *GetObjects() { return &m_objects; }

    bool IsShutDown() const;                                                            // 0x4bbda0: invented name
    bool Add(DuplicatedObject *object);                                                 // 0x4bbde0: invented name
    void Remove(DuplicatedObject *object);                                              // 0x4bbe40: invented name
    void MoveToMasters(DuplicatedObject *object);                                       // 0x4bbf00: invented name
    void MoveToDuplicas(DuplicatedObject *object);                                      // 0x4bbf60: invented name

private:
    bool m_bShutDown;               // +0x00
    bool m_bStarted;                // +0x01: guess
    InstanceControl m_control;      // +0x04
    ObjectSet m_objects;            // +0x18
    ObjectSet m_masters;            // +0x2c: the objects about which this station decides
    ObjectSet m_copies;             // +0x40
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_OBJECT_DIRECTORY_H
