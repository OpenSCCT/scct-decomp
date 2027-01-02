// action.h -- objects that push bodies in every step
//
// hkAction, hkUnaryAction and hkBinaryAction and the members of their construction records are names in the library's
// class table (0x1131bc70, 0x1131bd38). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_ACTION_H

#include "../entity_listener.h"
#include "../hk_array.h"
#include "../hk_serializable.h"
#include "../step_info.h"

class hkEntity;
class hkRigidBody;
class hkSimulationIsland;
class hkWorld;

class hkAction : public hkSerializable, public hkEntityListener {
public:
    static hkClass s_class; // 0x1131bc70

    struct Cinfo {
        Cinfo(); // 0x5681e0

        unsigned int m_userData;
    };

    HK_COUNTED_ALLOCATION(HK_USE_ACTION)

    hkAction() : m_world(0), m_userData(0) {}
    hkAction(const Cinfo& cinfo); // 0x56d2c0
    virtual const hkClass* getClass() const;
    virtual void applyAction(const hkStepInfo& stepInfo) = 0;
    virtual void getBodies(hkArray<hkEntity*>& bodies) = 0;

    void getCinfo(Cinfo& cinfo) const;          // 0x56d2a0
    void updateFromCinfo(const Cinfo& cinfo);   // 0x56d2b0
    void setWorld(hkWorld* world) { m_world = world; }

    hkWorld* m_world;
    hkSimulationIsland* m_simulationIsland;
    unsigned int m_userData;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_ACTION_H
