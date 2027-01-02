// matrix_transpose.h -- the transpose that the Direct3D materials use for their shader constants
#ifndef CAMPAIGN_D3D_MATRIX_TRANSPOSE_H
#define CAMPAIGN_D3D_MATRIX_TRANSPOSE_H

#include "../math/core_math.h"

// VIEW: part of FMatrix, to be joined with math/core_math.h. The name of the view is invented.
struct FMatrixView : public FMatrix {
    // FMatrixView::Transpose: swaps the rows and the columns. Retail keeps it as a function of
    // its own (0x3b85f0). The name is invented.
    FMatrix Transpose() const;
};

#endif
