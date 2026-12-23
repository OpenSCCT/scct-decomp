/* constant_vectors.c -- static initializers of the engine's constants: names for parts of GMath,
   the identity matrix and one product */

/* GMath is an FGlobalMath. Seen as numbers it starts with the unit axis system (the origin and three
   axes), the scale one, and the axis system of a view. */
extern float GMath[];
extern const float *GMath_Zero;
extern const float *GMath_UnitX;
extern const float *GMath_UnitY;
extern const float *GMath_UnitZ;
extern const float *GMath_One;
extern const float *GDownVector;

extern float GClipToTextureMatrix[];
extern const float *GMath_Identity;

/* A half, 0.12 and their product. What the product is for is not known. */
extern const float GHalf;
extern const float GTwelveHundredths;
extern float GHalfOfTwelveHundredths;

/* Constructs GMath_Zero: GMath.UnitCoords.Origin */
void __cdecl InitZeroVector(void)
{
    GMath_Zero = &GMath[0];
}

/* Constructs GMath_UnitX: GMath.UnitCoords.XAxis */
void __cdecl InitUnitX(void)
{
    GMath_UnitX = &GMath[3];
}

/* Constructs GMath_UnitY: GMath.UnitCoords.YAxis */
void __cdecl InitUnitY(void)
{
    GMath_UnitY = &GMath[6];
}

/* Constructs GMath_UnitZ: GMath.UnitCoords.ZAxis */
void __cdecl InitUnitZ(void)
{
    GMath_UnitZ = &GMath[9];
}

/* Constructs GDownVector: GMath.ViewCoords.YAxis */
void __cdecl InitDownVector(void)
{
    GDownVector = &GMath[23];
}

/* Constructs GMath_One: GMath.UnitScale.Scale */
void __cdecl InitOneVector(void)
{
    GMath_One = &GMath[12];
}

/* Constructs GMath_Identity */
void __cdecl InitIdentity(void)
{
    GMath_Identity = GClipToTextureMatrix;
}

/* Computes a product of two constants */
void __cdecl InitHalfOfTwelveHundredths(void)
{
    GHalfOfTwelveHundredths = GHalf * GTwelveHundredths;
}
