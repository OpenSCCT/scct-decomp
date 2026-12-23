// versus_mgm_image_region.cpp -- a named rectangle of a texture and its texture coordinates

#include "versus_magma_library.h"
#include "versus_mgm_files.h"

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
