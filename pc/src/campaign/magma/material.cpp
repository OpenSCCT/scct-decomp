// material.cpp -- where a material's region lies in its texture
#include "materials.h"

namespace magma {

// Material::GetTextureWidth
int Material::GetTextureWidth() const
{
    return textureWidth;
}

// Material::GetTextureHeight
int Material::GetTextureHeight() const
{
    return textureHeight;
}

// Material::GetWidth
float Material::GetWidth() const
{
    return float(region.GetWidth()) / GetTextureWidth();
}

// Material::GetHeight
float Material::GetHeight() const
{
    return float(region.GetHeight()) / GetTextureHeight();
}

// Material::GetLeft
float Material::GetLeft() const
{
    return float(region.left) / GetTextureWidth();
}

// Material::GetTop
float Material::GetTop() const
{
    return float(region.top) / GetTextureHeight();
}

// Material::SetWidth
void Material::SetWidth(float width)
{
    region.right = region.left + int(GetTextureWidth() * width);
}

// Material::SetHeight
void Material::SetHeight(float height)
{
    region.bottom = region.top + int(GetTextureHeight() * height);
}

// Material::SetLeft
void Material::SetLeft(float left)
{
    region.MoveTo(GetTextureWidth() * left, region.top);
}

// Material::SetTop
void Material::SetTop(float top)
{
    region.MoveTo(region.left, GetTextureHeight() * top);
}

} // namespace magma
