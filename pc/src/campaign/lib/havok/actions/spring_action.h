// spring_action.h -- a spring between two bodies
//
// The class name and the members of the construction record are names in the library's class table (0x1131bf24). The
// other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ACTIONS_SPRING_ACTION_H
#define CAMPAIGN_LIB_HAVOK_ACTIONS_SPRING_ACTION_H

#include "../hk_math.h"
#include "../rigid_body.h"
#include "binary_action.h"

class hkSpringAction : public hkBinaryAction {
public:
    struct Cinfo : public hkBinaryAction::Cinfo {
        Cinfo(); // 0x578680

        // Takes the points as they lie in the bodies, and the length from where the bodies are now (0x5850b0).
        void setInBodySpace(
            hkRigidBody* bodyA, hkRigidBody* bodyB, const hkVector4& pivotA, const hkVector4& pivotB)
        {
            m_bodyA = bodyA;
            m_bodyB = bodyB;
            m_pivotA = pivotA;
            m_pivotB = pivotB;
            hkVector4 pointA;
            pointA.setTransformedPoint(bodyA->getTransform(), pivotA);
            hkVector4 pointB;
            pointB.setTransformedPoint(bodyB->getTransform(), pivotB);
            hkVector4 distance;
            distance.setSub(pointA, pointB);
            m_restLength = distance.length3();
        }

        hkVector4 m_pivotA;
        hkVector4 m_pivotB;
        hkReal m_restLength;
        hkReal m_strength;
        hkReal m_damping;
        hkBool m_onCompression;
        hkBool m_onExtension;
    };

    hkSpringAction(const Cinfo& cinfo);
    virtual const hkClass* getClass() const;
    virtual void applyAction(const hkStepInfo& stepInfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);

    hkVector4 m_lastForce;
    hkVector4 m_pivotA;
    hkVector4 m_pivotB;
    hkReal m_restLength;
    hkReal m_strength;
    hkReal m_damping;
    hkBool m_onCompression;
    hkBool m_onExtension;
};

#endif // CAMPAIGN_LIB_HAVOK_ACTIONS_SPRING_ACTION_H
