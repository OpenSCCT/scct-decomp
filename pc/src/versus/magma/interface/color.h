// color.h -- a color of the Magma library as four numbers from zero to one
#ifndef VERSUS_MAGMA_INTERFACE_COLOR_H
#define VERSUS_MAGMA_INTERFACE_COLOR_H

#include "../../build.h"
#include "../../../unreal_types.h"

// The name is invented.
class FMagmaColor {
public:
    // Opaque white.
    FMagmaColor();
    FMagmaColor(FLOAT InB, FLOAT InG, FLOAT InR, FLOAT InA) : B(InB), G(InG), R(InR), A(InA) {}
    FMagmaColor(DWORD Color);
    ~FMagmaColor() {}

    operator DWORD() const;
    FMagmaColor operator*(const FMagmaColor &Other) const;
    FMagmaColor &operator*=(const FMagmaColor &Other)
    {
        B *= Other.B;
        G *= Other.G;
        R *= Other.R;
        A *= Other.A;
        return *this;
    }

    FLOAT B, G, R, A;
};

#endif
