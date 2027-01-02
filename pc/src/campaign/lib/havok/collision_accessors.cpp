// collision_accessors.cpp -- short members of the collision classes that give or set a single thing
//
// Retail has each of them as a function of its own that hardly anyone calls, because the callers have it inline. The
// names in this file are invented.
#include "bv_tree_agent.h"
#include "null_agent.h"

// VIEW: part of hkPenetrationCollector, to be joined with collision.h
class hkPenetrationCollectorAccess : public hkPenetrationCollector {
public:
    hkBool stopsEarly() const;
    hkBool isDone() const;
};

// VIEW: part of hkContactPoint, to be joined with collision.h
class hkContactPointAccess : public hkContactPoint {
public:
    const hkVector4& getNormal() const;
};

// VIEW: part of hkCollisionSettings, to be joined with collision.h
class hkCollisionSettingsAccess {
public:
    void setSkipFarPairs(bool skip);

    char m_skipFarPairs;
};

// VIEW: part of hkMaterial, to be joined with rigid_body.h
class hkMaterialQuality {
public:
    void setQuality(char quality);

    char m_quality;
};

// VIEW: part of hkBool, to be joined with havok_base.h
class hkBoolAccess {
public:
    void set(bool value);
    hkBool isEqual(hkBoolAccess other) const;
    hkBool isNotEqual(bool value) const;

    char m_bool;
};

// A number in a class of its own.
class hkNumber {
public:
    void set(const int& value);

    int m_value;
};

// 0x534fa0 and 0x534fb0, which the header has inline.
hkBool (*hkBvTreeAgentGetSkipSameBox)() = &hkBvTreeAgent::getSkipSameBox;
void (*hkBvTreeAgentSetSkipSameBox)(hkBool) = &hkBvTreeAgent::setSkipSameBox;

// Makes the settings, which gives their constructor.
hkCollisionSettings hkDefaultCollisionSettings;

// Whether the collector needs no more pairs.
hkBool hkPenetrationCollectorAccess::stopsEarly() const
{
    return m_earlyOut;
}

// The same once more, from another file of the library.
hkBool hkPenetrationCollectorAccess::isDone() const
{
    return m_earlyOut;
}

// The direction from the second body to the first one.
const hkVector4& hkContactPointAccess::getNormal() const
{
    return m_normal;
}

// Whether agents may skip a pair that cannot have met.
void hkCollisionSettingsAccess::setSkipFarPairs(bool skip)
{
    m_skipFarPairs = skip;
}

// Sets how carefully the collision detection treats the body.
void hkMaterialQuality::setQuality(char quality)
{
    m_quality = quality;
}

// Takes a truth value over.
void hkBoolAccess::set(bool value)
{
    m_bool = value;
}

// Whether two values are the same.
hkBool hkBoolAccess::isEqual(hkBoolAccess other) const
{
    return m_bool == other.m_bool;
}

// Whether the value differs from a plain one.
hkBool hkBoolAccess::isNotEqual(bool value) const
{
    return m_bool != value;
}

// Takes a number over.
void hkNumber::set(const int& value)
{
    m_value = value;
}

// The agent for two bodies that do not collide.
hkNullAgent* hkGetNullAgent()
{
    return &hkNullAgent::s_instance;
}

// A place some bytes behind another one.
const void* hkAddBytes(const void* start, int numBytes)
{
    return reinterpret_cast<const char*>(start) + numBytes;
}
