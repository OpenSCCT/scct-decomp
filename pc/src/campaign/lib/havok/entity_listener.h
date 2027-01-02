// entity_listener.h -- the object that hears what happens to a body
//
// The names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ENTITY_LISTENER_H
#define CAMPAIGN_LIB_HAVOK_ENTITY_LISTENER_H

class hkEntity;

// Hears when a body goes away, leaves the world or comes to it.
class hkEntityListener {
public:
    virtual ~hkEntityListener() {}
    virtual void entityDeleted(hkEntity* entity) {}
    virtual void entityRemoved(hkEntity* entity) {}
    virtual void entityAdded(hkEntity* entity) {}
};

#endif // CAMPAIGN_LIB_HAVOK_ENTITY_LISTENER_H
