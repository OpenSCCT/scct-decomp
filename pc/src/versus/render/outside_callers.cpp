// outside_callers.cpp --

#include "light_map_shape.h"

void Escape(void *);

// UseSmallFunctions
void UseSmallFunctions()
{
    FVector (FVector::*Difference)(const FVector &) const = &FVector::operator-;
    FVector (FVector::*Product)(FLOAT) const = &FVector::operator*;
    INT (*Floor)(FLOAT) = &appFloor;
    FLOAT (*SquareRoot)(FLOAT) = &appFastSqrt;
    FLOAT (*Greater)(FLOAT, FLOAT) = &Max<FLOAT>;
    FLOAT (*Magnitude)(FLOAT) = &Abs<FLOAT>;
    Escape(&Difference);
    Escape(&Product);
    Escape(&Floor);
    Escape(&SquareRoot);
    Escape(&Greater);
    Escape(&Magnitude);
}

class FLevelSceneNode {
public:
    virtual ~FLevelSceneNode();
};

class FCameraSceneNode : public FLevelSceneNode {
public:
    virtual ~FCameraSceneNode();
};

class FActorSceneNode : public FLevelSceneNode {
public:
    virtual ~FActorSceneNode();
};

// Scaffolding for the link, not part of any unit.
void DestroySceneNodes(FLevelSceneNode *Level, FCameraSceneNode *Camera, FActorSceneNode *Actor)
{
    Level->FLevelSceneNode::~FLevelSceneNode();
    Camera->FCameraSceneNode::~FCameraSceneNode();
    Actor->FActorSceneNode::~FActorSceneNode();
}
