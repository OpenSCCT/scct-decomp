// constant_vectors.cpp -- static initializers of the engine's constants: names for parts of GMath,
// the identity matrix and one product
#include "core_math.h"
#include "down_vector.h"

extern FMatrix GClipToTextureMatrix;
extern const FMatrix *GMath_Identity;

// A half, 0.12 and their product. What the product is for is not known.
extern const FLOAT GHalf;
extern const FLOAT GTwelveHundredths;
extern FLOAT GHalfOfTwelveHundredths;

// The original has no functions of its own here: it defines the six constants and the compiler writes
// their initializers. With this file's flags it writes one for a plain reference to a part of GMath when
// an object with a destructor stands before it. It fills in an FConstantVector at build time.

// Fills in GMath_Zero.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_Zero
void InitZeroVector()
{
    GMath_Zero.Vector = &GMath.UnitCoords.Origin;
}

// Fills in GMath_UnitX.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_UnitX
void InitUnitX()
{
    GMath_UnitX.Vector = &GMath.UnitCoords.XAxis;
}

// Fills in GMath_UnitY.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_UnitY
void InitUnitY()
{
    GMath_UnitY.Vector = &GMath.UnitCoords.YAxis;
}

// Fills in GMath_UnitZ.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_UnitZ
void InitUnitZ()
{
    GMath_UnitZ.Vector = &GMath.UnitCoords.ZAxis;
}

// Fills in GDownVector.
// FAKEMATCH: the initializer the compiler writes for the definition of GDownVector
void InitDownVector()
{
    GDownVector.Vector = &GMath.ViewCoords.YAxis;
}

// Fills in GMath_One.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_One
void InitOneVector()
{
    GMath_One.Vector = &GMath.UnitScale.Scale;
}

// Fills in GMath_Identity.
// FAKEMATCH: the initializer the compiler writes for the definition of GMath_Identity
void InitIdentity()
{
    GMath_Identity = &GClipToTextureMatrix;
}

// Computes a product of two constants
void InitHalfOfTwelveHundredths()
{
    GHalfOfTwelveHundredths = GHalf * GTwelveHundredths;
}
