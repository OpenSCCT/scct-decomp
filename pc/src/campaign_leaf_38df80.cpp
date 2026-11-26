// campaign_leaf_38df80.cpp -- free function at VA 0x10c8df80: returns the reciprocal of the length
// of the longest of the first three rows of the 4x4 matrix Matrix (one over its largest axis
// scale). The class, member, function and local names are invented.

#include "campaign_crt_sqrt.h"
#include "unreal_math.h"

class UnkType_10c8df80
{
public:
    float M[4][4];
};

// Unk_10c8df80
float Unk_10c8df80(const UnkType_10c8df80& Matrix)
{
    FVector Scale(Matrix.M[0][0] * Matrix.M[0][0] + Matrix.M[0][1] * Matrix.M[0][1]
            + Matrix.M[0][2] * Matrix.M[0][2],
        Matrix.M[1][0] * Matrix.M[1][0] + Matrix.M[1][1] * Matrix.M[1][1]
            + Matrix.M[1][2] * Matrix.M[1][2],
        Matrix.M[2][0] * Matrix.M[2][0] + Matrix.M[2][1] * Matrix.M[2][1]
            + Matrix.M[2][2] * Matrix.M[2][2]);
    float MaxScale = Scale.X > Scale.Y ? Scale.X : Scale.Y;

    MaxScale = Scale.Z > MaxScale ? Scale.Z : MaxScale;
    return 1.0f / (float)sqrt(MaxScale);
}
