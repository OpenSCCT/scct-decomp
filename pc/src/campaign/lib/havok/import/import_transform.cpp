// import_transform.cpp -- turns vectors and rotations of a .hke file into the axes of the game
//
// The names of the functions are invented.
#include "import_transform.h"

// Turns a vector.
void hkImportTransform::transformVector(hkVector4& vector) const
{
    vector.setRotated(m_matrix, vector);
}

// Turns the axis of a rotation. A mirror also changes the sense.
void hkImportTransform::transformRotation(hkQuaternion& rotation) const
{
    hkVector4 axis = rotation.m_vector;
    axis.setRotated(m_matrix, axis);
    rotation.m_vector(0) = axis(0);
    rotation.m_vector(1) = axis(1);
    rotation.m_vector(2) = axis(2);
    if (m_isMirror) {
        rotation.m_vector.w = -rotation.m_vector.w;
    }
}

// Turns a rotation matrix.
void hkImportTransform::transformMatrix(hkRotation& rotation) const
{
    rotation.changeBasis(m_matrix);
}

// Turns a rotation and a translation.
void hkImportTransform::transformPlace(hkTransform& place) const
{
    place.m_rotation.changeBasis(m_matrix);
    place.m_translation.setRotated(m_matrix, place.m_translation);
}

// A mirror changes the sense of an angle.
void hkImportTransform::transformAngle(hkReal& angle) const
{
    if (m_isMirror) {
        angle = -angle;
    }
}

// Takes a matrix. It is a mirror when its determinant is -1.
void hkImportTransform::setMatrix(const hkRotation& matrix)
{
    m_matrix = matrix;
    m_isMirror = hkMath::fabs(matrix.getDeterminant() + 1.0f) < 0.01f;
}

// Turns two limits of an angle.
void hkImportTransform::transformLimits(hkReal& minimum, hkReal& maximum) const
{
    transformAngle(minimum);
    transformAngle(maximum);
    if (minimum > maximum) {
        hkReal temporary = minimum;
        minimum = maximum;
        maximum = temporary;
    }
}

// Makes the matrix of a mode.
void hkImportTransform::setMode(Mode mode)
{
    hkRotation matrix;
    matrix.setIdentity();
    switch (mode) {
    case UNCHANGED:
        break;
    case MIRROR_X:
        matrix.m_column0(0) = -1.0f;
        break;
    case MIRROR_Y:
        matrix.m_column1(1) = -1.0f;
        break;
    case MIRROR_Z:
        matrix.m_column2(2) = -1.0f;
        break;
    case SWAP_Y_AND_Z:
        matrix.m_column0.set(1.0f, 0.0f, 0.0f);
        matrix.m_column1.set(0.0f, 0.0f, 1.0f);
        matrix.m_column2.set(0.0f, 1.0f, 0.0f);
        break;
    default:
        return;
    }
    setMatrix(matrix);
}

// Constructor.
hkImportTransform::hkImportTransform(Mode mode)
{
    setMode(mode);
}
