// versus_bsp_node_filter_matrix_link.cpp -- link context for versus_bsp_node_filter.cpp:
// FMatrix::TransformFPlane, so that the constructor of the mirror scene is known not to throw
typedef float FLOAT;

struct FVector {
    FLOAT X, Y, Z;
};

struct FPlane : public FVector {
    FLOAT W;
};

struct FMatrix {
    FLOAT M[4][4];

    FPlane TransformFPlane(const FPlane &P) const;
};

// FMatrix::TransformFPlane
FPlane FMatrix::TransformFPlane(const FPlane &P) const
{
    FPlane Result;
    Result.X = P.X * M[0][0] + P.Y * M[1][0] + P.Z * M[2][0] + P.W * M[3][0];
    Result.Y = P.X * M[0][1] + P.Y * M[1][1] + P.Z * M[2][1] + P.W * M[3][1];
    Result.Z = P.X * M[0][2] + P.Y * M[1][2] + P.Z * M[2][2] + P.W * M[3][2];
    Result.W = P.X * M[0][3] + P.Y * M[1][3] + P.Z * M[2][3] + P.W * M[3][3];
    return Result;
}
