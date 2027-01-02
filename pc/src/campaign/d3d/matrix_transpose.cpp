// matrix_transpose.cpp -- swaps the rows and the columns of a matrix for the shader constants
#include "matrix_transpose.h"

// FMatrixView::Transpose: returns the matrix with its rows and columns swapped. Two materials
// call it before they hand a texture transform to a vertex shader. The name is invented.
FMatrix FMatrixView::Transpose() const
{
    FMatrix Result;
    Result.M[0][0] = M[0][0];
    Result.M[0][1] = M[1][0];
    Result.M[0][2] = M[2][0];
    Result.M[0][3] = M[3][0];
    Result.M[1][0] = M[0][1];
    Result.M[1][1] = M[1][1];
    Result.M[1][2] = M[2][1];
    Result.M[1][3] = M[3][1];
    Result.M[2][0] = M[0][2];
    Result.M[2][1] = M[1][2];
    Result.M[2][2] = M[2][2];
    Result.M[2][3] = M[3][2];
    Result.M[3][0] = M[0][3];
    Result.M[3][1] = M[1][3];
    Result.M[3][2] = M[2][3];
    Result.M[3][3] = M[3][3];
    return Result;
}
