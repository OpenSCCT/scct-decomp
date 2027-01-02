// contact_manager_registration.cpp -- hkWorld tells its dispatcher who makes the contact managers
//
// The names in this file are invented.
#include "../hk_world.h"
#include "contact_managers.h"

// Makes a factory for managers that do nothing, which gives its constructor and its table.
hkNullContactManagerFactory* hkMakeNullContactManagerFactory()
{
    return new hkNullContactManagerFactory;
}

// Bodies that push each other apart, those that only tell their listeners, and those that do neither.
void hkWorld::registerContactManagers()
{
    hkContactManagerFactory* solved = new hkSolvedContactManagerFactory(this);
    hkContactManagerFactory* reporting = new hkReportingContactManagerFactory(this);
    hkContactManagerFactory* null = new hkNullContactManagerFactory;
    hkCollisionDispatcher* dispatcher = m_collisionDispatcher;
    dispatcher->registerContactManagerFactory(solved, 1);
    dispatcher->registerContactManagerFactory(reporting, 2);
    dispatcher->registerContactManagerFactory(null, 3);
    solved->removeReference();
    reporting->removeReference();
    null->removeReference();
}
