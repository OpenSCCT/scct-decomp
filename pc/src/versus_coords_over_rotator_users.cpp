// versus_coords_over_rotator_users.cpp -- an ordinary caller of FCoords::operator/ for the link
//
// Never a unit of its own. Compiled without /GL, so the link keeps the operator on the calling
// convention its class declares, as in retail.
struct FRotator;

struct FCoords {
    float Axes[12];

    FCoords operator/(const FRotator &Rot) const;
};

void UseCoordsOverRotator(FCoords *Coords, const FRotator &Rotation)
{
    Coords[1] = Coords[0] / Rotation;
}
