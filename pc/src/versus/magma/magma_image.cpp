// magma_image.cpp -- a rectangle, and a named one of a texture with its texture coordinates

#include "interface/library.h"
#include "files.h"

// MgmImageRegion::Translate
void MgmImageRegion::Translate(INT DeltaX, INT DeltaY)
{
    Left += DeltaX;
    Right += DeltaX;
    Top += DeltaY;
    Bottom += DeltaY;
}

// MgmMaterial::MgmMaterial
MgmMaterial::MgmMaterial()
{
}

// MgmMaterial::GetWidthScale
FLOAT MgmMaterial::GetWidthScale()
{
    return (Region.Right - Region.Left) / (FLOAT)GetSize().X;
}

// MgmMaterial::GetHeightScale
FLOAT MgmMaterial::GetHeightScale()
{
    return (FLOAT)(Region.Bottom - Region.Top) / GetSize().Y;
}

// MgmMaterial::GetLeftScale
FLOAT MgmMaterial::GetLeftScale()
{
    return Region.Left / (FLOAT)GetSize().X;
}

// MgmMaterial::GetTopScale
FLOAT MgmMaterial::GetTopScale()
{
    return (FLOAT)Region.Top / GetSize().Y;
}
