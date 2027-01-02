// linear_parametric_curve.h -- hkLinearParametricCurve, a path of straight pieces
//
// The class name and the members of the construction record come from the library's class description. The other names
// are invented.
#ifndef CAMPAIGN_LIB_HAVOK_LINEAR_PARAMETRIC_CURVE_H
#define CAMPAIGN_LIB_HAVOK_LINEAR_PARAMETRIC_CURVE_H

#include "cinfo_functions.h"
#include "hk_math.h"

// A path that a number describes.
class hkParametricCurve : public hkSerializable {
public:
    struct Cinfo {
        Cinfo(); // 0x56d490
    };

    // The point at t.
    virtual void getPoint(hkReal t, hkVector4& point) const = 0;
    // The point of the path that is nearest to another one. The search starts at t.
    virtual hkReal getNearestPoint(hkReal t, const hkVector4& near, hkVector4& point) const = 0;
    // The direction of the path at t.
    virtual void getTangent(hkReal t, hkVector4& tangent) const = 0;
    virtual hkReal getStart() const = 0;
    virtual hkReal getEnd() const = 0;
    virtual hkReal getLengthFromStart(hkReal t) const = 0;
    // A direction at right angles to the path at t.
    virtual void getBinormal(hkReal t, hkVector4& binormal) const = 0;
    virtual hkBool isClosedLoop() const = 0;
    virtual void getPoints(hkArray<hkVector4>& points) const = 0;
};

class hkLinearParametricCurve : public hkParametricCurve {
public:
    HK_SIZED_ALLOCATION(hkLinearParametricCurve, HK_USE_SHAPE)

    struct Cinfo : public hkParametricCurve::Cinfo {
        Cinfo(); // 0x718af0

        hkReal m_smoothingFactor;
        hkBool m_closedLoop;
        hkArray<hkVector4> m_points;
    };

    hkLinearParametricCurve();
    hkLinearParametricCurve(const Cinfo& cinfo);

    void getCinfo(Cinfo& cinfo) const;
    void updateFromCinfo(const Cinfo& cinfo);
    void addPoint(const hkVector4& point);
    void setClosedLoop(hkBool closedLoop) { m_closedLoop = closedLoop; }

    virtual const hkClass* getClass() const;
    virtual void getPoint(hkReal t, hkVector4& point) const;
    virtual hkReal getNearestPoint(hkReal t, const hkVector4& near, hkVector4& point) const;
    virtual void getTangent(hkReal t, hkVector4& tangent) const;
    virtual hkReal getStart() const;
    virtual hkReal getEnd() const;
    virtual hkReal getLengthFromStart(hkReal t) const;
    virtual void getBinormal(hkReal t, hkVector4& binormal) const;
    virtual hkBool isClosedLoop() const;
    virtual void getPoints(hkArray<hkVector4>& points) const;

    hkReal m_smoothingFactor;
    hkBool m_closedLoop;
    hkArray<hkVector4> m_points;
    hkArray<hkReal> m_distances; // from the start to each point
};

// The whole part of a number (0x570030). The name is invented.
int hkTruncateToInt(hkReal value);

// The description of the class.
extern const hkClass hkLinearParametricCurveClass;

#endif // CAMPAIGN_LIB_HAVOK_LINEAR_PARAMETRIC_CURVE_H
