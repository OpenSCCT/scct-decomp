// skid_marks.cpp -- the marks the wheels of a vehicle leave behind
#include "skid_marks.h"

// hkWheelSkidMarks::setNumPoints: makes room for numPoints points without strength. The name is
// invented.
void hkWheelSkidMarks::setNumPoints(int numPoints)
{
    m_numPoints = numPoints;
    m_nextPoint = 0;
    m_points.setSize(numPoints, hkSkidMarkPoint());
}

// hkVehicleSkidMarks::hkVehicleSkidMarks: marks of numWheels wheels with numPoints points each. The
// name is invented.
hkVehicleSkidMarks::hkVehicleSkidMarks(int numWheels, int numPoints)
{
    m_numWheels = numWheels;
    m_wheels.setSize(numWheels, hkWheelSkidMarks());
    for (int i = 0; i < numWheels; ++i) {
        m_wheels[i].setNumPoints(numPoints);
    }
}

// hkVehicleSkidMarks::~hkVehicleSkidMarks: the array frees the marks.
hkVehicleSkidMarks::~hkVehicleSkidMarks()
{
}

// The functions of the two arrays.
template class hkObjectArray<hkSkidMarkPoint>;
template class hkObjectArray<hkWheelSkidMarks>;
