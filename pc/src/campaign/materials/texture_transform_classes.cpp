// texture_transform_classes.cpp -- how the texture transforms of the SCX materials are constructed
#include "texture_transform_views.h"

// UTexTransform::UTexTransform: a transform starts as one that changes nothing
UTexTransform::UTexTransform()
{
    m_transform = GIdentityTexTransform;
}

// UTexTransformBasic::UTexTransformBasic
UTexTransformBasic::UTexTransformBasic() {}

// UTexTransformOscillator::UTexTransformOscillator
UTexTransformOscillator::UTexTransformOscillator() {}

// UTexTransform::InternalConstructor: the entry of the class registration that constructs an object in its place
void UTexTransform::InternalConstructor(void *Place)
{
    new(Place) UTexTransform;
}

// UTexTransformBasic::InternalConstructor: the entry of the class registration that constructs an object
void UTexTransformBasic::InternalConstructor(void *Place)
{
    new(Place) UTexTransformBasic;
}

// UTexTransformOscillator::InternalConstructor: the entry of the class registration that constructs an object
void UTexTransformOscillator::InternalConstructor(void *Place)
{
    new(Place) UTexTransformOscillator;
}
