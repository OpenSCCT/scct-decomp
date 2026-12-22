// versus_mgm_image_region.cpp -- a named rectangle of a texture and its texture coordinates

#include "versus_magma_library.h"
#include "versus_mgm_keyframes.h"

// The engine-independent part of a Magma material: its name and its rectangle in the texture.
// The name ID of a resource, zero until it is known.
struct MgmResourceId {
    DWORD Value;

    MgmResourceId() : Value(0) {}
};

class MgmImageBase {
public:
    virtual ~MgmImageBase() {}
};

class FMagmaStreamBase : public MgmImageBase {
public:
    FMagmaStreamBase();
    virtual ~FMagmaStreamBase();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2() = 0;
    virtual void VirtualSlot3() = 0;
    virtual MgmPoint GetSize() = 0;

    FLOAT GetWidthScale();
    FLOAT GetHeightScale();
    FLOAT GetLeftScale();
    FLOAT GetTopScale();

private:
    MagmaString Name;
    MgmResourceId Id;
    short Left, Right, Top, Bottom;
};

// FMagmaStreamBase::FMagmaStreamBase
FMagmaStreamBase::FMagmaStreamBase()
    : Left(0), Right(0), Top(0), Bottom(0)
{
}

// FMagmaStreamBase::GetWidthScale
FLOAT FMagmaStreamBase::GetWidthScale()
{
    return (Right - Left) / (FLOAT)GetSize().X;
}

// FMagmaStreamBase::GetHeightScale
FLOAT FMagmaStreamBase::GetHeightScale()
{
    return (FLOAT)(Bottom - Top) / GetSize().Y;
}

// FMagmaStreamBase::GetLeftScale
FLOAT FMagmaStreamBase::GetLeftScale()
{
    return Left / (FLOAT)GetSize().X;
}

// FMagmaStreamBase::GetTopScale
FLOAT FMagmaStreamBase::GetTopScale()
{
    return (FLOAT)Top / GetSize().Y;
}
