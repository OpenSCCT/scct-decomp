// world_linear_caster.cpp -- hkWorldLinearCaster, which moves a shape through the world and finds what it meets
//
// The names in this file are invented.
#include "../collision_dispatcher.h"
#include "world_casts.h"

// VIEW: part of hkLinearCastInput, to be joined with collision.h
class hkMeasuredLinearCastInput : public hkLinearCastInput {
public:
    void setPath(const hkVector4& path, hkReal tolerance);
};

// VIEW: part of hkBroadPhase, to be joined with broad_phase.h
class hkBoxCastBroadPhase : public hkRayBroadPhase {
public:
    struct Input {
        Input() : unk_30(0) {}

        hkVector4 m_from;
        hkVector4 m_to;
        hkVector4 m_halfSize;
        int unk_30;
    };

    // Finds everything whose box a box meets on its way.
    virtual void castAabb(const Input& input, hkBroadPhaseRayListener* listener) const = 0;
};

// Takes the path of the cast and notes its length. An invented name.
void hkMeasuredLinearCastInput::setPath(const hkVector4& path, hkReal tolerance)
{
    m_path = path;
    m_extraTolerance = path.length3();
    m_tolerance = tolerance;
}

// Casts the shape at a thing whose box it meets. An invented name.
hkReal hkWorldLinearCaster::handleMet(const hkBroadPhaseHandle* handle, int rayIndex)
{
    const hkCollidable* collidable = static_cast<const hkCollidable*>(handle);
    const hkCollidable* body = static_cast<const hkCollidable*>(handle);
    const hkShape* shape = body->m_shape;
    if (!shape || m_collidable == body) {
        return m_collector->m_earlyOutDistance;
    }
    if (m_filter->isCollisionEnabled(*m_collidable, *collidable)) {
        int type = shape->getType();
        hkCastFunction castShape = m_castInput.m_dispatcher->getCastFunction(m_shapeType, type);
        castShape(*m_collidable, *body, m_castInput, *m_collector, m_startCollector);
    }
    return m_collector->m_earlyOutDistance;
}
