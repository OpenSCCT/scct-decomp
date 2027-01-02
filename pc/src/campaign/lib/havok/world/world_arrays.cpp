// world_arrays.cpp -- the functions of the arrays of hkWorld that retail also has as functions of their own
//
// Callers have them inline. Elements of one size share their code, so retail does not say which kind of element each
// copy belongs to. The element types here are guesses among those the world keeps.
#include "../array_views.h"
#include "../hk_stack_array.h"
#include "../hk_world.h"
#include "../rigid_body.h"
#include "broad_phase.h"
#include "simulation_island.h"
#include "world_listeners.h"

template class hkArray<hkSimulationIsland*>;
template class hkArray<hkEntity*>;
template class hkArray<hkConstraint*>;
template class hkArray<hkAction*>;
template class hkArray<hkPhantom*>;
template class hkArray<hkBroadPhaseHandle*>;
template class hkArray<hkActionListener*>;
template class hkArray<hkEntityListener*>;
template class hkArray<hkConstraintListener*>;
template class hkArray<hkWorldPhantomListener*>;
template class hkArray<hkContactListener*>;
template class hkArray<hkIslandActivationListener*>;
template class hkArray<hkEntityActivationListener*>;
template class hkArray<hkStepListener*>;
template class hkArray<hkIntegrationListener*>;
template class hkArray<hkWorldDeletionListener*>;
template class hkArray<hkWorldObject*>;
template class hkArray<hkRigidBody*>;
template class hkArray<int>;
template class hkArray<hkReal>;
template class hkArray<short>;

template hkArray<hkAgentEntry>::hkArray();
template int hkArray<hkAgentEntry>::getSize() const;
template int hkArray<hkAgentEntry>::getCapacity() const;
template hkAgentEntry* hkArray<hkAgentEntry>::begin();
template hkAgentEntry* hkArray<hkAgentEntry>::end();
template hkAgentEntry& hkArray<hkAgentEntry>::operator[](int i);
template void hkArray<hkAgentEntry>::clear();
template void hkArray<hkAgentEntry>::popBack();
template void hkArray<hkAgentEntry>::pushBack(const hkAgentEntry& value);
template void hkArray<hkAgentEntry>::reserveDoubling(int numElements);
template void hkArray<hkAgentEntry>::setSize(int numElements);
template void hkArray<hkAgentEntry>::removeAt(int index);
template void hkArray<hkAgentEntry>::removeAtInOrder(int index);

template hkArray<hkBroadPhasePair>::hkArray();
template int hkArray<hkBroadPhasePair>::getSize() const;
template int hkArray<hkBroadPhasePair>::getCapacity() const;
template hkBroadPhasePair* hkArray<hkBroadPhasePair>::begin();
template hkBroadPhasePair* hkArray<hkBroadPhasePair>::end();
template hkBroadPhasePair& hkArray<hkBroadPhasePair>::operator[](int i);
template void hkArray<hkBroadPhasePair>::clear();
template void hkArray<hkBroadPhasePair>::popBack();
template void hkArray<hkBroadPhasePair>::pushBack(const hkBroadPhasePair& value);
template void hkArray<hkBroadPhasePair>::reserveDoubling(int numElements);
template void hkArray<hkBroadPhasePair>::setSize(int numElements);
template void hkArray<hkBroadPhasePair>::removeAt(int index);
template void hkArray<hkBroadPhasePair>::removeAtInOrder(int index);

template hkArray<hkIslandLink>::hkArray();
template int hkArray<hkIslandLink>::getSize() const;
template int hkArray<hkIslandLink>::getCapacity() const;
template hkIslandLink* hkArray<hkIslandLink>::begin();
template hkIslandLink* hkArray<hkIslandLink>::end();
template hkIslandLink& hkArray<hkIslandLink>::operator[](int i);
template void hkArray<hkIslandLink>::clear();
template void hkArray<hkIslandLink>::popBack();
template void hkArray<hkIslandLink>::pushBack(const hkIslandLink& value);
template void hkArray<hkIslandLink>::reserveDoubling(int numElements);
template void hkArray<hkIslandLink>::setSize(int numElements);
template void hkArray<hkIslandLink>::removeAt(int index);
template void hkArray<hkIslandLink>::removeAtInOrder(int index);

template hkArray<hkAabb>::hkArray();
template int hkArray<hkAabb>::getSize() const;
template int hkArray<hkAabb>::getCapacity() const;
template hkAabb* hkArray<hkAabb>::begin();
template hkAabb* hkArray<hkAabb>::end();
template hkAabb& hkArray<hkAabb>::operator[](int i);
template void hkArray<hkAabb>::clear();
template void hkArray<hkAabb>::popBack();
template void hkArray<hkAabb>::pushBack(const hkAabb& value);
template void hkArray<hkAabb>::reserveDoubling(int numElements);
template void hkArray<hkAabb>::setSize(int numElements);
template void hkArray<hkAabb>::removeAt(int index);
template void hkArray<hkAabb>::removeAtInOrder(int index);

template hkArray<hkProperty>::hkArray();
template int hkArray<hkProperty>::getSize() const;
template int hkArray<hkProperty>::getCapacity() const;
template hkProperty* hkArray<hkProperty>::begin();
template hkProperty* hkArray<hkProperty>::end();
template hkProperty& hkArray<hkProperty>::operator[](int i);
template void hkArray<hkProperty>::clear();
template void hkArray<hkProperty>::popBack();
template void hkArray<hkProperty>::pushBack(const hkProperty& value);
template void hkArray<hkProperty>::reserveDoubling(int numElements);
template void hkArray<hkProperty>::setSize(int numElements);
template void hkArray<hkProperty>::removeAt(int index);
template void hkArray<hkProperty>::removeAtInOrder(int index);

template hkArray<hkVector4>::hkArray();
template int hkArray<hkVector4>::getSize() const;
template int hkArray<hkVector4>::getCapacity() const;
template hkVector4* hkArray<hkVector4>::begin();
template hkVector4* hkArray<hkVector4>::end();
template hkVector4& hkArray<hkVector4>::operator[](int i);
template void hkArray<hkVector4>::clear();
template void hkArray<hkVector4>::popBack();
template void hkArray<hkVector4>::pushBack(const hkVector4& value);
template void hkArray<hkVector4>::reserveDoubling(int numElements);
template void hkArray<hkVector4>::setSize(int numElements);
template void hkArray<hkVector4>::removeAt(int index);
template void hkArray<hkVector4>::removeAtInOrder(int index);

template hkArrayView<hkSimulationIsland*>::hkArrayView(hkSimulationIsland** data, int size, int capacity);
template void hkArrayView<hkSimulationIsland*>::setSizeUnchecked(int numElements);
template hkArrayView<hkEntity*>::hkArrayView(hkEntity** data, int size, int capacity);
template void hkArrayView<hkEntity*>::setSizeUnchecked(int numElements);
template hkArrayView<hkConstraint*>::hkArrayView(hkConstraint** data, int size, int capacity);
template void hkArrayView<hkConstraint*>::setSizeUnchecked(int numElements);
template hkArrayView<hkAgentEntry>::hkArrayView(hkAgentEntry* data, int size, int capacity);
template void hkArrayView<hkAgentEntry>::setSizeUnchecked(int numElements);
template hkArrayView<hkBroadPhasePair>::hkArrayView(hkBroadPhasePair* data, int size, int capacity);
template void hkArrayView<hkBroadPhasePair>::setSizeUnchecked(int numElements);
template hkArrayView<hkIslandLink>::hkArrayView(hkIslandLink* data, int size, int capacity);
template void hkArrayView<hkIslandLink>::setSizeUnchecked(int numElements);

template hkBroadPhasePair* hkAllocateStack<hkBroadPhasePair>(int numElements);
template void hkDeallocateStack<hkBroadPhasePair>(hkBroadPhasePair* p, int numElements);
template hkEntity** hkAllocateStack<hkEntity*>(int numElements);
template void hkDeallocateStack<hkEntity*>(hkEntity** p, int numElements);
template hkAabb* hkAllocateStack<hkAabb>(int numElements);
template void hkDeallocateStack<hkAabb>(hkAabb* p, int numElements);
template hkBroadPhaseHandle** hkAllocateStack<hkBroadPhaseHandle*>(int numElements);
template void hkDeallocateStack<hkBroadPhaseHandle*>(hkBroadPhaseHandle** p, int numElements);
template hkIslandLink* hkAllocateStack<hkIslandLink>(int numElements);
template void hkDeallocateStack<hkIslandLink>(hkIslandLink* p, int numElements);
template hkConstraint** hkAllocateStack<hkConstraint*>(int numElements);
template void hkDeallocateStack<hkConstraint*>(hkConstraint** p, int numElements);
template hkAgentEntry* hkAllocateStack<hkAgentEntry>(int numElements);
template void hkDeallocateStack<hkAgentEntry>(hkAgentEntry* p, int numElements);
template hkAction** hkAllocateStack<hkAction*>(int numElements);
template void hkDeallocateStack<hkAction*>(hkAction** p, int numElements);
