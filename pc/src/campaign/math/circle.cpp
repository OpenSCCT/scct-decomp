// circle.cpp -- FCircle, a circle on the ground or where two spheres meet
#include "circle.h"

// FCircle::FCircle: a circle without extent at the origin. The type's name is invented.
FCircle::FCircle() : Center(GDefaultVector), Radius(0.f)
{
}

// FCircle::FCircle: a circle from its center and radius. The type's name is invented.
FCircle::FCircle(const FVector &InCenter, FLOAT InRadius) : Center(InCenter), Radius(InRadius)
{
}
