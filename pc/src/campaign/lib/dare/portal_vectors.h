// portal_vectors.h -- the vectors of the sound occlusion code. All names are invented.
#ifndef CAMPAIGN_LIB_DARE_PORTAL_VECTORS_H
#define CAMPAIGN_LIB_DARE_PORTAL_VECTORS_H

#include <math.h>

#include "sound_library.h"

#define VECTOR_PI 3.14159265358979323846

// A vector with three components.
class SoundVector3 {
public:
    SoundVector3() {}
    SoundVector3(float newX, float newY, float newZ);
    SoundVector3 &operator=(const SoundVector3 &other);

    float operator*(const SoundVector3 &other) const;
    float SquaredLength() const;
    float Length() const;
    void SetLength(float length);
    SoundVector3 Normal() const;
    void Turn(float angle);

    float x;
    float y;
    float z;
};

// A vector with two components.
class SoundVector2 {
public:
    SoundVector2();
    void *operator new(size_t size);
    void operator delete(void *memory);
    SoundVector2(float newX, float newY);

    SoundVector2 Scaled(const float &factor) const;
    float operator*(const SoundVector2 &other) const;
    float Cross(const SoundVector2 &other) const;
    float SquaredLength() const;
    void Turn(float angle);
    float Length() const;
    void SetLength(float length);
    SoundVector2 Normal() const;

    float x;
    float y;
};

#endif
