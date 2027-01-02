// vehicle_framework.cpp -- hkVehicleFramework: a vehicle with a name and the marks its wheels leave
#include "vehicle_framework.h"

// hkSkidMarkPoint::hkSkidMarkPoint: a pair of points of the same strength. The name is invented.
hkSkidMarkPoint::hkSkidMarkPoint(const hkVector4& left, const hkVector4& right,
                                 const hkReal& strength)
{
    m_left = left;
    m_left.w = strength;
    m_right = right;
    m_right.w = strength;
}

// hkWheelSkidMarks::addPoint: puts a point into the ring, unless it and the one before it have no
// strength. The name is invented.
void hkWheelSkidMarks::addPoint(const hkSkidMarkPoint& point)
{
    if (point.m_right.w != 0.0f
        || m_points[(m_nextPoint + m_numPoints - 1) % m_numPoints].m_right.w != 0.0f) {
        m_points[m_nextPoint] = point;
        m_nextPoint = (m_nextPoint + 1) % m_numPoints;
    }
}

// hkVehicleFramework::getCinfo: fills a construction record that makes the same vehicle. The name
// comes from the class description.
void hkVehicleFramework::getCinfo(Cinfo& cinfo) const
{
    cinfo.m_minSkidmarkEnergy = m_minSkidmarkEnergy;
    cinfo.m_maxSkidmarkEnergy = m_maxSkidmarkEnergy;
    cinfo.m_numSkidPoints = m_skidMarks.m_wheels[0].m_numPoints;
    cinfo.m_vehicle = m_vehicle;
    for (int i = 0; i < MAX_NAME_LENGTH; ++i) {
        cinfo.m_vehicleName[i] = m_vehicleName[i];
    }
}

// hkVehicleFramework::updateSkidMarks: adds a point to the mark of each wheel, as strong as the
// wheel's skid. The name is invented.
void hkVehicleFramework::updateSkidMarks(const hkVector4& offset)
{
    // How far the marks lie above the ground.
    const hkReal height = 0.05f;
    const hkReal maxStrength = 255.0f;

    hkVector4 rightAxis;
    int numWheels = m_vehicle->m_wheels->m_numWheels;
    rightAxis.setRotated(m_vehicle->m_chassisMotionState->m_motion->m_state.m_transform.m_rotation,
        m_vehicle->m_chassis->m_rightAxis);
    for (int i = 0; i < numWheels; ++i) {
        const hkWheelsComponent* wheels = m_vehicle->m_wheels;
        const hkWheelsComponent::Wheel& wheel = wheels->getWheel(i);
        hkReal strength = wheel.m_skidEnergy - m_minSkidmarkEnergy;
        if (strength > 0.0f) {
            strength = strength / (m_maxSkidmarkEnergy - m_minSkidmarkEnergy) * maxStrength;
            strength = strength > maxStrength ? maxStrength : strength;
        } else {
            strength = 0.0f;
        }
        hkReal width = wheels->m_wheelsWidth[i];

        hkVector4 raise;
        raise.setMul(height, wheel.m_contactNormal);
        hkVector4 position;
        position.setAdd(raise, wheel.m_contactPoint);
        hkVector4 toLeft;
        toLeft.setMul(width * -0.5f, rightAxis);
        hkVector4 left;
        left.setAdd(toLeft, position);
        hkVector4 toRight;
        toRight.setMul(width * 0.5f, rightAxis);
        hkVector4 right;
        right.setAdd(toRight, position);
        left.setAdd(left, offset);
        right.setAdd(right, offset);
        m_skidMarks.m_wheels[i].addPoint(hkSkidMarkPoint(left, right, strength));
    }
}

// hkVehicleFramework::getSkidMarks: the mark of one wheel, the oldest point first. The name is
// invented.
void hkVehicleFramework::getSkidMarks(int wheel, SkidMark* marks) const
{
    const hkWheelSkidMarks& skidMarks = m_skidMarks.m_wheels[wheel];
    int numPoints = skidMarks.m_numPoints;
    for (int i = 0; i < numPoints; ++i) {
        const hkSkidMarkPoint& point = skidMarks.getPoint(i);
        marks[i].m_left = point.m_left;
        marks[i].m_right = point.m_right;
    }
}

// hkVehicleFramework::setMembers: takes the values of a construction record over and starts new
// marks. The name is invented.
void hkVehicleFramework::setMembers(const Cinfo& cinfo)
{
    int numWheels = cinfo.m_vehicle->m_wheels->m_numWheels;
    m_skidMarks = hkVehicleSkidMarks(numWheels, cinfo.m_numSkidPoints);
    m_minSkidmarkEnergy = cinfo.m_minSkidmarkEnergy;
    m_maxSkidmarkEnergy = cinfo.m_maxSkidmarkEnergy;
    m_vehicle = cinfo.m_vehicle;
    for (int i = 0; i < MAX_NAME_LENGTH; ++i) {
        m_vehicleName[i] = cinfo.m_vehicleName[i];
    }
}

// hkVehicleFramework::updateFromCinfo: takes the values of a construction record over. The name
// comes from the class description.
void hkVehicleFramework::updateFromCinfo(const Cinfo& cinfo)
{
    setMembers(cinfo);
}

// hkVehicleFramework::hkVehicleFramework: makes the vehicle a construction record describes.
hkVehicleFramework::hkVehicleFramework(const Cinfo& cinfo)
    : m_vehicle(cinfo.m_vehicle),
        m_skidMarks(cinfo.m_vehicle->m_wheels->m_numWheels, cinfo.m_numSkidPoints)
{
    setMembers(cinfo);
}
