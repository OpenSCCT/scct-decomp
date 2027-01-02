// vector_accessors.cpp -- short members of hkVector4, hkMatrix3 and hkTransform that give or set a single thing
//
// Retail has each of them as a function of its own that nobody calls, because every caller has it inline. The names in
// this file are invented.
#include "hk_math.h"
#include "sort.h"

// A corner of a convex shape. Its fourth number is the number of the corner, with the exponent of 0.5 above it.
class hkVertex : public hkVector4 {
public:
    enum { EXPONENT = 0x3f000000 };

    int getId() const;
};

// The same in the cache of the distance algorithm, where the corner is the second vector.
class hkCachedVertex {
public:
    int getId() const;
    void setId(int id);

    hkVector4 m_first;
    hkVector4 m_second;
};

// VIEW: part of hkVector4, to be joined with hk_math.h
class hkVector4Access : public hkVector4 {
public:
    static const hkVector4& getZero();
    int getIdFromW() const;
};

// VIEW: part of hkMatrix3, to be joined with hk_math.h
class hkMatrix3Access : public hkMatrix3 {
public:
    hkVector4& getColumn(int index);
};

// VIEW: part of hkTransform, to be joined with hk_math.h
class hkTransformAccess : public hkTransform {
public:
    void setTranslation(const hkVector4& translation);
};

// The number of a corner.
int hkVertex::getId() const
{
    return reinterpret_cast<const int&>(w) & ~EXPONENT;
}

// The number of the second corner.
int hkCachedVertex::getId() const
{
    return reinterpret_cast<const int&>(m_second.w) & ~hkVertex::EXPONENT;
}

// Sets the number of the second corner.
void hkCachedVertex::setId(int id)
{
    reinterpret_cast<int&>(m_second.w) = id | hkVertex::EXPONENT;
}

// The vector of zeros.
const hkVector4& hkVector4Access::getZero()
{
    return hkZeroVector;
}

// The number that a vector carries in its fourth place.
int hkVector4Access::getIdFromW() const
{
    return reinterpret_cast<const int&>(w) & ~hkVertex::EXPONENT;
}

// A column of a matrix.
hkVector4& hkMatrix3Access::getColumn(int index)
{
    return (&m_column0)[index];
}

// Moves a transform to another place.
void hkTransformAccess::setTranslation(const hkVector4& translation)
{
    m_translation = translation;
}

// Exchanges two numbers.
void hkSwapReals(hkReal& a, hkReal& b)
{
    hkSwap(a, b);
}
