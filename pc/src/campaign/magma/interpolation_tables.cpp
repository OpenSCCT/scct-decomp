// interpolation_tables.cpp -- the values between two keyframes, from a table for each mode
#include "geometry.h"
#include "allocator.h"
#include "interpolation.h"
#include <math.h>

namespace magma {

// Interpolator::BuildTables
void Interpolator::BuildTables(unsigned int count)
{
    sampleCount = count;
    for (int mode = INTERPOLATION_Linear; mode < INTERPOLATION_Count; ++mode)
        tables[mode] = (float *)Malloc(count * sizeof(float), 0);

    {
        const double step = 1.0 / count;
        for (unsigned int i = 0; i < count; ++i)
            tables[INTERPOLATION_Linear][i] = i * step;
    }

    {
        const double step = 1.0 / count;
        for (unsigned int i = 0; i < count; ++i) {
            const double t = i * step;
            tables[INTERPOLATION_Square][i] = t * t;
        }
    }

    {
        const double step = 1.0 / count;
        for (unsigned int i = 0; i < count; ++i)
            tables[INTERPOLATION_Root][i] = sqrt(i * step);
    }

    {
        const double halfPi = 3.14159265358979 / 2.0;
        const double step = halfPi * (1.0 / count);
        for (unsigned int i = 0; i < count; ++i)
            tables[INTERPOLATION_Sin][i] = sin(i * step);
    }

    {
        const double step = 1.0 / count;
        for (unsigned int i = 0; i < count; ++i) {
            const double t = i * step - 1.0;
            tables[INTERPOLATION_Circle][i] = sqrt(1.0 - t * t);
        }
    }

    for (unsigned int i = 0; i < count; ++i)
        tables[INTERPOLATION_CircleDecel][i] = 1.0f - tables[INTERPOLATION_Circle][count - 1 - i];
}

// Interpolator::Mix
float Interpolator::Mix(float from, float to, const Blend &blend) const
{
    const float difference = to - from;
    const float fraction = (float)blend.elapsed / (float)blend.duration;
    if (blend.mode == INTERPOLATION_Linear)
        return from + difference * fraction;
    return from + difference * GetCoefficient(blend.mode, (int)(sampleCount * fraction));
}

// Interpolator::Interpolator
Interpolator::Interpolator() : sampleCount(0)
{
    for (int i = 0; i < INTERPOLATION_Count; ++i)
        tables[i] = 0;
    BuildTables(300);
}

// Interpolator::~Interpolator
Interpolator::~Interpolator()
{
    if (sampleCount > 0) {
        for (int mode = INTERPOLATION_Linear; mode < INTERPOLATION_Count; ++mode)
            Free(tables[mode]);
    }
}

// MixColor
Color MixColor(Color from, Color to, const Blend &blend)
{
    Color result;
    result.alpha = MixValue(from.alpha, to.alpha, blend);
    result.red = MixValue(from.red, to.red, blend);
    result.green = MixValue(from.green, to.green, blend);
    result.blue = MixValue(from.blue, to.blue, blend);
    return result;
}

} // namespace magma
