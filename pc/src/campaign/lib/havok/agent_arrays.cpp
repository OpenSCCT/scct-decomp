// agent_arrays.cpp -- the functions of arrays that retail has on their own beside the collision agents
//
// Callers have them inline. Elements of one size share their code, so retail does not say which kind of element each
// copy belongs to. The element types here are guesses.
#include "aabb.h"
#include "array_views.h"
#include "collision.h"
#include "collision_dispatcher.h"
#include "hk_stack_array.h"
#include "shapes.h"
#include "world/broad_phase.h"
#include "world_object.h"

class hkCollisionFilter;
class hkDebugDisplay;
class hkPenetrationCollector;
class hkPointCollector;

// Two shape types and the number of bytes that stand for eight bytes in an array.
struct hkShapeKeyPair {
    int m_keyA;
    int m_keyB;
};

// An element of eighty bytes, as the lists of the penetration depth have.
struct hkDepthEntry {
    hkVector4 m_vectors[5];
};

// Seven words, the size of an element in the lists of the dispatcher.
struct hkAgentTypeEntry {
    int m_words[7];
};

template class hkArray<const hkCollisionAgent*>;
template class hkArray<hkCollisionAgent*>;
template class hkArray<hkShape*>;
template class hkArray<const hkShape*>;
template class hkArray<hkCollisionFilter*>;
template class hkArray<hkContactManager*>;
template class hkArray<hkPointCollector*>;
template class hkArray<hkPenetrationCollector*>;
template class hkArray<hkClass*>;
template class hkArray<hkCountedObject*>;
template class hkArray<const hkCollisionBody*>;
template class hkArray<hkDebugDisplay*>;
template class hkArray<void*>;
template class hkArray<char*>;
template class hkArray<unsigned int>;

template int hkArray<hkShapeKeyPair>::getSize() const;
template int hkArray<hkShapeKeyPair>::getCapacity() const;
template hkShapeKeyPair* hkArray<hkShapeKeyPair>::begin();
template const hkShapeKeyPair* hkArray<hkShapeKeyPair>::begin() const;
template hkShapeKeyPair* hkArray<hkShapeKeyPair>::end();
template hkShapeKeyPair& hkArray<hkShapeKeyPair>::operator[](int i);
template void hkArray<hkShapeKeyPair>::clear();
template void hkArray<hkShapeKeyPair>::popBack();
template void hkArray<hkShapeKeyPair>::pushBack(const hkShapeKeyPair& value);
template hkShapeKeyPair& hkArray<hkShapeKeyPair>::expandOne();
template void hkArray<hkShapeKeyPair>::pushBackUnchecked(const hkShapeKeyPair& value);
template void hkArray<hkShapeKeyPair>::reserveDoubling(int numElements);
template void hkArray<hkShapeKeyPair>::setSize(int numElements);
template void hkArray<hkShapeKeyPair>::removeAt(int index);
template void hkArray<hkShapeKeyPair>::removeAtInOrder(int index);
template void hkArray<hkShapeKeyPair>::releaseMemory();

template int hkArray<hkAgentTypeEntry>::getSize() const;
template int hkArray<hkAgentTypeEntry>::getCapacity() const;
template hkAgentTypeEntry* hkArray<hkAgentTypeEntry>::begin();
template const hkAgentTypeEntry* hkArray<hkAgentTypeEntry>::begin() const;
template hkAgentTypeEntry* hkArray<hkAgentTypeEntry>::end();
template hkAgentTypeEntry& hkArray<hkAgentTypeEntry>::operator[](int i);
template void hkArray<hkAgentTypeEntry>::clear();
template void hkArray<hkAgentTypeEntry>::popBack();
template void hkArray<hkAgentTypeEntry>::pushBack(const hkAgentTypeEntry& value);
template hkAgentTypeEntry& hkArray<hkAgentTypeEntry>::expandOne();
template void hkArray<hkAgentTypeEntry>::pushBackUnchecked(const hkAgentTypeEntry& value);
template void hkArray<hkAgentTypeEntry>::reserveDoubling(int numElements);
template void hkArray<hkAgentTypeEntry>::setSize(int numElements);
template void hkArray<hkAgentTypeEntry>::removeAt(int index);
template void hkArray<hkAgentTypeEntry>::removeAtInOrder(int index);
template void hkArray<hkAgentTypeEntry>::releaseMemory();

template int hkArray<hkVector4>::getSize() const;
template int hkArray<hkVector4>::getCapacity() const;
template hkVector4* hkArray<hkVector4>::begin();
template const hkVector4* hkArray<hkVector4>::begin() const;
template hkVector4* hkArray<hkVector4>::end();
template hkVector4& hkArray<hkVector4>::operator[](int i);
template void hkArray<hkVector4>::clear();
template void hkArray<hkVector4>::popBack();
template void hkArray<hkVector4>::pushBack(const hkVector4& value);
template hkVector4& hkArray<hkVector4>::expandOne();
template void hkArray<hkVector4>::pushBackUnchecked(const hkVector4& value);
template void hkArray<hkVector4>::reserveDoubling(int numElements);
template void hkArray<hkVector4>::setSize(int numElements);
template void hkArray<hkVector4>::removeAt(int index);
template void hkArray<hkVector4>::removeAtInOrder(int index);
template void hkArray<hkVector4>::releaseMemory();

template int hkArray<hkAabb>::getSize() const;
template int hkArray<hkAabb>::getCapacity() const;
template hkAabb* hkArray<hkAabb>::begin();
template const hkAabb* hkArray<hkAabb>::begin() const;
template hkAabb* hkArray<hkAabb>::end();
template hkAabb& hkArray<hkAabb>::operator[](int i);
template void hkArray<hkAabb>::clear();
template void hkArray<hkAabb>::popBack();
template void hkArray<hkAabb>::pushBack(const hkAabb& value);
template hkAabb& hkArray<hkAabb>::expandOne();
template void hkArray<hkAabb>::pushBackUnchecked(const hkAabb& value);
template void hkArray<hkAabb>::reserveDoubling(int numElements);
template void hkArray<hkAabb>::setSize(int numElements);
template void hkArray<hkAabb>::removeAt(int index);
template void hkArray<hkAabb>::removeAtInOrder(int index);
template void hkArray<hkAabb>::releaseMemory();

template hkArrayView<hkShape*>::hkArrayView(hkShape** data, int size, int capacity);
template void hkArrayView<hkShape*>::setSizeUnchecked(int numElements);
template hkArrayView<hkShapeKeyPair>::hkArrayView(hkShapeKeyPair* data, int size, int capacity);
template void hkArrayView<hkShapeKeyPair>::setSizeUnchecked(int numElements);
template hkArrayView<hkVector4>::hkArrayView(hkVector4* data, int size, int capacity);
template void hkArrayView<hkVector4>::setSizeUnchecked(int numElements);
template hkCollisionAgent** hkAddBytes<hkCollisionAgent*>(void* base, int numBytes);
template hkShape** hkAddBytes<hkShape*>(void* base, int numBytes);
template const hkShape** hkAddBytes<const hkShape*>(void* base, int numBytes);
template hkCollisionFilter** hkAddBytes<hkCollisionFilter*>(void* base, int numBytes);
template hkDepthEntry* hkArrayView<hkDepthEntry>::expandByUnchecked(int numElements);
template hkDepthEntry* hkArray<hkDepthEntry>::end();
template hkAabb* hkArrayView<hkAabb>::expandByUnchecked(int numElements);
template hkBroadPhasePair& hkArray<hkBroadPhasePair>::operator[](int i);
template hkBroadPhasePair& hkArray<hkBroadPhasePair>::expandOne();
template void hkArray<hkBroadPhasePair>::reserveDoubling(int numElements);
template hkProperty& hkArray<hkProperty>::operator[](int i);
template hkProperty& hkArray<hkProperty>::expandOne();
template void hkArray<hkProperty>::reserveDoubling(int numElements);
