// interpolation.h -- the values between two keyframes of a timeline
//
// The names are invented unless a comment says otherwise.
#ifndef CAMPAIGN_MAGMA_INTERPOLATION_H
#define CAMPAIGN_MAGMA_INTERPOLATION_H

namespace magma {

class Keyframe;

// The library's name table for INTERPOLATION, in its order.
enum InterpolationMode {
    INTERPOLATION_None,
    INTERPOLATION_Linear,
    INTERPOLATION_Square,
    INTERPOLATION_Root,
    INTERPOLATION_Sin,
    INTERPOLATION_Circle,
    INTERPOLATION_CircleDecel,
    INTERPOLATION_Count
};

// Where a timeline stands between two keyframes.
struct Blend {
    unsigned int duration, elapsed;
    InterpolationMode mode;
    const Keyframe *from, *to;
};

class Interpolator {
public:
    DECLARE_MAGMA_ALLOCATION

    Interpolator();
    ~Interpolator();
    void BuildTables(unsigned int count);
    float GetCoefficient(InterpolationMode mode, int index) const { return tables[mode][index]; }
    float Mix(float from, float to, const Blend &blend) const;

private:
    unsigned int sampleCount;
    float *tables[INTERPOLATION_Count];
};

extern Interpolator *interpolator;

inline Interpolator *GetInterpolator()
{
    return interpolator;
}

// The value between two values of any type.
template <class T>
inline T MixValue(const T &from, const T &to, const Blend &blend)
{
    return (T)GetInterpolator()->Mix((float)from, (float)to, blend);
}

} // namespace magma

#endif // CAMPAIGN_MAGMA_INTERPOLATION_H
