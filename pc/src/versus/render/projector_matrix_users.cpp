// projector_matrix_users.cpp -- ordinary callers of two FCoords functions, linked in as
// context and compiled without /GL, so the link keeps the convention their class declares
#define VERSUS_COORDS_AXES_CALLED   // retail calls the copy out of line
#include "projector_matrix.h"

// UseCoordsRotate
void UseCoordsRotate(FCoords *Coords, const FRotator &Rotation)
{
    Coords[1] = Coords[0] / Rotation;
}

// UseCoordsConstruct
void UseCoordsConstruct(FCoords *Coords, const FVector *Axes)
{
    *Coords = FCoords(Axes[0], Axes[1], Axes[2], Axes[3]);
}
