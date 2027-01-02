// portal_vectors.cpp -- the vectors of the sound occlusion code

#include "portal_vectors.h"

// SoundVector3::SoundVector3 -- takes the three components. The name is invented.
SoundVector3::SoundVector3(float newX, float newY, float newZ)
{
    x = newX;
    y = newY;
    z = newZ;
}

// SoundVector3::operator= -- copies another vector. The name is invented.
SoundVector3 &SoundVector3::operator=(const SoundVector3 &other)
{
    x = other.x;
    y = other.y;
    z = other.z;
    return *this;
}

// SoundVector3::operator* -- the dot product. The name is invented.
float SoundVector3::operator*(const SoundVector3 &other) const
{
    return x * other.x + y * other.y + z * other.z;
}

// SoundVector3::SquaredLength -- the sum of the squares. The name is invented.
float SoundVector3::SquaredLength() const
{
    return x * x + y * y + z * z;
}

// SoundVector3::Length -- the length of the vector. The name is invented.
float SoundVector3::Length() const
{
    return sqrtf(x * x + y * y + z * z);
}

// SoundVector3::SetLength -- scales the vector to a length. The name is invented.
void SoundVector3::SetLength(float length)
{
    float factor = length / Length();
    x *= factor;
    y *= factor;
    z *= factor;
}

// SoundVector3::Normal -- the vector with length 1. The name is invented.
SoundVector3 SoundVector3::Normal() const
{
    float length = sqrt(x * x + (y * y + z * z));
    SoundVector3 normal;
    normal.x = x;
    normal.y = y;
    normal.z = z;
    if (length == 0.0f) {
        return normal;
    }
    float factor = 1.0f / length;
    normal.x *= factor;
    normal.y *= factor;
    normal.z *= factor;
    return normal;
}

// SoundVector3::Turn -- turns the vector about the vertical axis. The name is invented.
void SoundVector3::Turn(float angle)
{
    float length = Length();
    float direction;
    if (x == 0.0f) {
        direction = y > 0.0f ? (float)(VECTOR_PI / 2) : (float)(3 * VECTOR_PI / 2);
    } else if (x > 0.0f) {
        if (y > 0.0f) {
            direction = atan(y / x);
        } else {
            direction = atan(y / x);
        }
    } else {
        if (y > 0.0f) {
            direction = atan(y / x) + VECTOR_PI;
        } else {
            direction = atan(y / x) + VECTOR_PI;
        }
    }
    direction += angle;
    x = cos(direction) * length;
    y = sin(direction) * length;
}

// SoundVector2::operator new -- memory of the sound library
void *SoundVector2::operator new(size_t size)
{
    return SND_fn_pvMallocSnd(size);
}

// SoundVector2::operator delete -- returns the memory
void SoundVector2::operator delete(void *memory)
{
    SND_fn_vFreeSnd(memory);
}

// SoundVector2::SoundVector2 -- the zero vector. The name is invented.
SoundVector2::SoundVector2()
{
    x = 0.0f;
    y = 0.0f;
}

// SoundVector2::SoundVector2 -- takes the two components. The name is invented.
SoundVector2::SoundVector2(float newX, float newY)
{
    x = newX;
    y = newY;
}

// SoundVector2::Scaled -- the product with a number. The name is invented.
SoundVector2 SoundVector2::Scaled(const float &factor) const
{
    return SoundVector2(x * factor, y * factor);
}

// SoundVector2::operator* -- the dot product. The name is invented.
float SoundVector2::operator*(const SoundVector2 &other) const
{
    return x * other.x + y * other.y;
}

// SoundVector2::Cross -- the cross product, a single number here. The name is invented.
float SoundVector2::Cross(const SoundVector2 &other) const
{
    return x * other.y - y * other.x;
}

// SoundVector2::SquaredLength -- the sum of the squares. The name is invented.
float SoundVector2::SquaredLength() const
{
    return x * x + y * y;
}

// SoundVector2::Turn -- turns the vector by an angle. The name is invented.
void SoundVector2::Turn(float angle)
{
    if (angle != 0.0f) {
        float length = Length();
        float direction;
        if (x == 0.0f) {
            direction = y > 0.0f ? (float)(VECTOR_PI / 2) : (float)(3 * VECTOR_PI / 2);
        } else if (x > 0.0f) {
            direction = atan(y / x);
        } else {
            direction = atan(y / x) + VECTOR_PI;
        }
        direction += angle;
        x = cos(direction) * length;
        y = sin(direction) * length;
    }
}

// SoundVector2::Length -- the length of the vector. The name is invented.
float SoundVector2::Length() const
{
    return sqrtf(x * x + y * y);
}

// SoundVector2::SetLength -- scales the vector to a length. The name is invented.
void SoundVector2::SetLength(float length)
{
    float current = Length();
    if (current != 0.0f) {
        float factor = length / current;
        x *= factor;
        y *= factor;
    }
}

// SoundVector2::Normal -- the vector with length 1. The name is invented.
SoundVector2 SoundVector2::Normal() const
{
    SoundVector2 normal;
    normal.x = x;
    normal.y = y;
    float length = sqrt(x * x + y * y);
    if (length == 0.0f) {
        return normal;
    }
    float factor = 1.0f / length;
    normal.x *= factor;
    normal.y *= factor;
    return normal;
}
