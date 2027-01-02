// path_joint.h -- holds a point of a body on a path of another
//
// The class name, the members of the construction record and hkParametricCurve are names in the library's class table
// (0x1131bb80, 0x1131bd60). The other names are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PATH_JOINT_H
#define CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PATH_JOINT_H

#include "constraint.h"
#include "joint_rows.h"

// An enumeration that takes one byte.
template<class T> class hkByteEnum {
public:
    hkByteEnum() {}
    hkByteEnum(T value) : m_value((signed char)value) {}
    operator T() const { return (T)m_value; }
    void set(T value) { m_value = (signed char)value; }
    hkBool operator==(T value) const { return m_value == (signed char)value; }

private:
    signed char m_value;
};

// A path in space.
class hkParametricCurve : public hkSerializable {
public:
    virtual const hkClass* getClass() const;
    virtual void getPoint(hkReal t, hkVector4& point) const = 0;
    // The place of the path next to a point, from a place where it was before.
    virtual hkReal getNearestPoint(hkReal t, const hkVector4& nearPoint, hkVector4& pointOnPath) const = 0;
    virtual void getTangent(hkReal t, hkVector4& tangent) const = 0;
    virtual hkReal getStart() const = 0;
    virtual hkReal getEnd() const = 0;
    virtual hkReal getLengthFromStart(hkReal t) const = 0;
    virtual void getBinormal(hkReal t, hkVector4& binormal) const = 0;
    virtual hkBool isClosedLoop() const = 0;
};

class hkPointToPathConstraint : public hkRigidConstraint {
public:
    static hkClass s_class; // 0x1131bb80

    // Which turns the path stops.
    enum OrientationConstraintType {
        CONSTRAIN_ORIENTATION_INVALID = 0,
        CONSTRAIN_ORIENTATION_NONE = 1,
        CONSTRAIN_ORIENTATION_ALLOW_SPIN = 2,
        CONSTRAIN_ORIENTATION_TO_PATH = 3,
        CONSTRAIN_ORIENTATION_MAX_ID = 4
    };
    enum { NUM_RESULTS = 7 };

    struct Cinfo : public hkConstraint::Cinfo {
        Cinfo();

        hkByteEnum<OrientationConstraintType> m_angularConstrainedDOF;
        hkParametricCurve* m_path;
        hkReal m_maxFrictionForce;
        hkTransform m_transform_OS_KS[2];
    };

    hkPointToPathConstraint(const Cinfo& cinfo);
    virtual ~hkPointToPathConstraint();
    virtual const hkClass* getClass() const;
    virtual hkConstraintResult* getResults() { return m_results; }
    virtual int getNumResults() const { return NUM_RESULTS; }
    virtual hkBool needsCallback() const { return true; }
    virtual int getType() const { return 3; }
    virtual void buildRows(const hkConstraintInput& input, hkConstraintOutput& output);
    virtual void getInfo(hkConstraintInfo& info) const;

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void setFromCinfo(const Cinfo& cinfo);

    hkParametricCurve* m_path;
    hkReal m_parameter;
    hkReal m_maxFrictionForce;
    hkTransform m_transform_OS_KS[2];
    hkVector4 m_pivot; // in the world
    hkVector4 m_tangentInA;
    hkVector4 m_normalInA;
    hkByteEnum<OrientationConstraintType> m_angularConstrainedDOF;
    hkConstraintResult m_results[NUM_RESULTS];
};

#endif // CAMPAIGN_LIB_HAVOK_CONSTRAINTS_PATH_JOINT_H
