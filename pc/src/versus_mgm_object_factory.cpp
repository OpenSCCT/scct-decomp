// versus_mgm_object_factory.cpp -- makes the Magma library's objects from their stored kind

#include "versus_magma_library.h"
#include "versus_mgm_keyframes.h"

// MgmPositionKeyframe::MgmPositionKeyframe
inline MgmPositionKeyframe::MgmPositionKeyframe()
{
    Position.X = 0;
    Position.Y = 0;
}

// MgmRectKeyframe::MgmRectKeyframe
MgmRectKeyframe::MgmRectKeyframe()
{
}

// The classes the factory makes. Only their sizes and constructors are known here, so each is
// named after its constructor's file offset, unless the object's role is known.

class MgmTextKeyframe_2ab090 : public MgmKeyframe {
public:
    MgmTextKeyframe_2ab090();

private:
    BYTE unk_0c[0x34 - 0xc];
};

class MgmTimedKey_2ab780 {
public:
    MgmTimedKey_2ab780(MgmKeyframe *InValue);

private:
    BYTE unk_00[0x20];
};

class MgmBlendTable_2abd00 {
public:
    MgmBlendTable_2abd00(INT Kind);

private:
    BYTE unk_00[0xd0];
};

// An area: a list of timed children. The first class is the plain area, the rest derive from it.
class MgmArea_2a4f70 {
public:
    MgmArea_2a4f70();
    virtual ~MgmArea_2a4f70();

private:
    BYTE unk_04[0x40 - 4];
};

class MgmArea_2ac380 : public MgmArea_2a4f70 {
public:
    MgmArea_2ac380();

private:
    BYTE unk_40[0x10];
};

class MgmArea_2ac230 : public MgmArea_2ac380 {
public:
    MgmArea_2ac230();
};

class MgmArea_2a76b0 : public MgmArea_2a4f70 {
public:
    MgmArea_2a76b0();

private:
    BYTE unk_40[0x30];
};

class MgmArea_2a01b0 : public MgmArea_2a4f70 {
public:
    MgmArea_2a01b0();
    virtual ~MgmArea_2a01b0();

    MgmPoint Origin;
};

// What a child of an area shows.
class MgmContent_Base {
public:
    virtual ~MgmContent_Base();
};

class MgmContent_2ac8b0 : public MgmContent_Base {
public:
    MgmContent_2ac8b0();

private:
    BYTE unk_04[0x44];
};

class MgmContent_2a13a0 : public MgmContent_Base {
public:
    MgmContent_2a13a0();

private:
    BYTE unk_04[0x44];
};

class MgmContent_2a13c0 : public MgmContent_Base {
public:
    MgmContent_2a13c0();

private:
    BYTE unk_04[0x44];
};

class MgmContent_2afb10 : public MgmContent_Base {
public:
    MgmContent_2afb10();

private:
    BYTE unk_04[0x3c];
};

class MgmContent_2aa840 : public MgmContent_Base {
public:
    MgmContent_2aa840(INT Arg0, INT Arg1, INT Arg2);

private:
    BYTE unk_04[0xb0];
};

class MgmContent_2aed10 : public MgmContent_Base {
public:
    MgmContent_2aed10();

private:
    BYTE unk_04[0x74];
};

class MgmContent_2ae220 : public MgmContent_Base {
public:
    MgmContent_2ae220();

private:
    BYTE unk_04[0xac];
};

// A child of an area, built around its content.
class MgmChild_2b0b80 {
public:
    MgmChild_2b0b80(MgmContent_Base *Content);

private:
    BYTE unk_00[0x54];
};

class MgmChild_2a83f0 : public MgmChild_2b0b80 {
public:
    MgmChild_2a83f0(MgmContent_Base *Content);

private:
    BYTE unk_54[0xe8 - 0x54];
};

class MgmChild_2b0210 : public MgmChild_2a83f0 {
public:
    MgmChild_2b0210(MgmContent_Base *Content);

private:
    DWORD unk_e8;
};

class MgmChild_2afd90 : public MgmChild_2a83f0 {
public:
    MgmChild_2afd90(MgmContent_Base *Content);

private:
    DWORD unk_e8;
};

// The interface the game gives the library: it makes the contents that need the engine.
class MgmHostInterface {
public:
    virtual MgmContent_Base *CreateImage();
    virtual MgmContent_Base *CreateText();
    virtual MgmContent_Base *CreateSubArea();
};

class MgmDeviceInterface {
public:
    virtual ~MgmDeviceInterface();
};

class MgmPlatformInterface {
public:
    virtual void VirtualSlot0();
};

// The object behind the global at 0x10c75ea0.
class MgmObjectFactory {
public:
    MgmObjectFactory(MgmHostInterface *InHost, MgmDeviceInterface *InDevice,
        MgmPlatformInterface *InPlatform);
    virtual ~MgmObjectFactory();

    MgmKeyframe *CreateKeyframe(INT Kind);
    MgmTimedKey_2ab780 *CreateTimedKey(INT Kind);
    MgmBlendTable_2abd00 *CreateBlendTable(INT Kind);
    MgmArea_2a4f70 *CreateArea(INT Kind);
    MgmContent_Base *CreateContent(INT Kind);
    MgmChild_2b0b80 *CreateChild(INT Kind);

private:
    MgmHostInterface *Host;
    MgmDeviceInterface *Device;
    MgmPlatformInterface *Platform;
};

extern MgmObjectFactory *GMgmObjectFactory;

// MagmaShutdownC
void MagmaShutdownC()
{
    delete GMgmObjectFactory;
    GMgmObjectFactory = 0;
}

// MgmObjectFactory::MgmObjectFactory
MgmObjectFactory::MgmObjectFactory(MgmHostInterface *InHost, MgmDeviceInterface *InDevice,
    MgmPlatformInterface *InPlatform)
    : Host(InHost), Device(InDevice), Platform(InPlatform)
{
}

// MgmObjectFactory::~MgmObjectFactory
MgmObjectFactory::~MgmObjectFactory()
{
    delete Host;
    delete Device;
    delete Platform;
}

// MgmObjectFactory::CreateKeyframe
MgmKeyframe *MgmObjectFactory::CreateKeyframe(INT Kind)
{
    switch (Kind) {
    case 4:
        return new MgmImage;
    case 6:
        return new MgmTextKeyframe_2ab090;
    case 0:
    case 1:
    case 2:
    case 3:
    case 7:
    case 8:
    case 10:
        return new MgmPositionKeyframe;
    case 9:
        return new MgmRectKeyframe;
    }
    return 0;
}

// MgmObjectFactory::CreateTimedKey
MgmTimedKey_2ab780 *MgmObjectFactory::CreateTimedKey(INT Kind)
{
    return new MgmTimedKey_2ab780(CreateKeyframe(Kind));
}

// MgmObjectFactory::CreateBlendTable
MgmBlendTable_2abd00 *MgmObjectFactory::CreateBlendTable(INT Kind)
{
    switch (Kind) {
    case 1:
        return new MgmBlendTable_2abd00(1);
    }
    return 0;
}

// CreateMgmObjectFactory
void CreateMgmObjectFactory(MgmHostInterface *Host, MgmDeviceInterface *Device,
    MgmPlatformInterface *Platform)
{
    GMgmObjectFactory = new MgmObjectFactory(Host, Device, Platform);
}

// MgmArea_2a01b0::MgmArea_2a01b0
MgmArea_2a01b0::MgmArea_2a01b0()
{
}

// MgmObjectFactory::CreateArea
MgmArea_2a4f70 *MgmObjectFactory::CreateArea(INT Kind)
{
    switch (Kind) {
    case 1:
        return new MgmArea_2a4f70;
    case 2:
        return new MgmArea_2ac380;
    case 0:
        return new MgmArea_2a76b0;
    case 3:
        return new MgmArea_2ac230;
    case 4:
        return new MgmArea_2a01b0;
    }
    return 0;
}

// MgmObjectFactory::CreateContent
MgmContent_Base *MgmObjectFactory::CreateContent(INT Kind)
{
    switch (Kind) {
    case 4:
        return Host->CreateImage();
    case 6:
        return Host->CreateText();
    case 1:
        return new MgmContent_2ac8b0;
    case 2:
        return new MgmContent_2a13a0;
    case 3:
        return new MgmContent_2a13c0;
    case 0:
        return new MgmContent_2afb10;
    case 8:
        return new MgmContent_2aa840(0, 1, 0);
    case 7:
        return new MgmContent_2aed10;
    case 10:
        return new MgmContent_2ae220;
    case 9:
        return Host->CreateSubArea();
    }
    return 0;
}

// MgmObjectFactory::CreateChild
MgmChild_2b0b80 *MgmObjectFactory::CreateChild(INT Kind)
{
    switch (Kind) {
    case 0:
    case 4:
    case 6:
    case 9:
        return new MgmChild_2b0b80(CreateContent(Kind));
    case 1:
    case 7:
    case 8:
    case 10:
        return new MgmChild_2a83f0(CreateContent(Kind));
    case 2:
        return new MgmChild_2b0210(CreateContent(2));
    case 3:
        return new MgmChild_2afd90(CreateContent(3));
    }
    return 0;
}
