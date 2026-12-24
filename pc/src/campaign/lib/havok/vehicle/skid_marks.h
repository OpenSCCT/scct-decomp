// skid_marks.h -- the marks the wheels of a vehicle leave behind
//
// No class description covers these types: all names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_SKID_MARKS_H
#define CAMPAIGN_LIB_HAVOK_SKID_MARKS_H

#include "../hk_math.h"
#include "../hk_object_array.h"

// Two points of a mark, one for each side of the wheel, with the strength of the mark in w (table
// at 0x111514b8).
class hkSkidMarkPoint : public hkBaseObject {
public:
    // A point without strength.
    hkSkidMarkPoint()
    {
        m_left.setZero();
        m_right.setZero();
    }
    hkSkidMarkPoint(const hkVector4& left, const hkVector4& right, const hkReal& strength);

    hkVector4 m_left;
    hkVector4 m_right;
};

// The points of one wheel; the oldest one is replaced first (table at 0x111514bc).
class hkWheelSkidMarks : public hkBaseObject {
public:
    // No points yet.
    hkWheelSkidMarks()
    {
        m_numPoints = 0;
        m_nextPoint = 0;
    }

    // Makes room for numPoints points without strength.
    // Point 0 is the oldest one.
    const hkSkidMarkPoint& getPoint(int i) const { return m_points[(m_nextPoint
        + i) % m_numPoints]; }
    void setNumPoints(int numPoints);
    void addPoint(const hkSkidMarkPoint& point);

    int m_nextPoint;
    int m_numPoints;
    hkObjectArray<hkSkidMarkPoint> m_points;
};

// The marks of all wheels (table at 0x11151c2c).
class hkVehicleSkidMarks : public hkBaseObject {
public:
    hkVehicleSkidMarks(int numWheels, int numPoints);
    virtual ~hkVehicleSkidMarks();

    int m_numWheels;
    hkObjectArray<hkWheelSkidMarks> m_wheels;
};

#endif // CAMPAIGN_LIB_HAVOK_SKID_MARKS_H
