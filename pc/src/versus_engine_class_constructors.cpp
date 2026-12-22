// versus_engine_class_constructors.cpp -- constructors of the mesh instance and null render device
// classes, with the functions that place such an object in storage already allocated
//
// The members listed are the ones the constructors set. Members and classes named after an
// offset or an address are not identified.
#include "versus_primitive_construction.h"

class UMeshInstance : public UPrimitive {
public:
    UMeshInstance() {}
    virtual ~UMeshInstance();
    BYTE unk_50[0x8];
};

class ULodMeshInstance : public UMeshInstance {
public:
    ULodMeshInstance() {}
    virtual ~ULodMeshInstance();
    BYTE unk_58[0x20];
};

// A mesh instance animated by vertex keys (vtable 0x10c0a830).
class UVertMeshInstance : public ULodMeshInstance {
public:
    UVertMeshInstance() : unk_9c(0) {}
    virtual ~UVertMeshInstance();
    static void InternalConstructor(void *Storage);

    TArray<FVector> unk_78;
    TArray<FVector> unk_84;
    BYTE unk_90[0x9c - 0x90];
    INT unk_9c;
};

// The engine packs its structures to four bytes.
#pragma pack(push, 4)

// The colours of a mesh instance: a list with a cache identifier (constructor at 0xa2f40).
class FRenderResource_A2F40 {
public:
    FRenderResource_A2F40();
    virtual INT GetCacheIdSlot();

    TArray<FElement_4> Items;
    unsigned __int64 CacheId;
    INT Revision;
};

class UStaticMeshInstance : public UObject {
public:
    UStaticMeshInstance() {}
    virtual ~UStaticMeshInstance();
    static void InternalConstructor(void *Storage);

    TArray<FElement_4> unk_28;
    FRenderResource_A2F40 unk_34;
};

#pragma pack(pop)

// The second base of a render device: one vtable pointer.
class FExec {
public:
    virtual void Exec();
};

class URenderDevice : public UObject, public FExec {
public:
    URenderDevice() {}
    virtual ~URenderDevice();

    BYTE unk_2c[0x34 - 0x2c];
    TArray<FElement_4> unk_34;
    BYTE unk_40[0xb0 - 0x40];
};

class UNullRenderDevice;

// The part of the null device that has the vtable at 0x10c0b7c8. Its name is invented.
class FNullRenderCaps {
public:
    FNullRenderCaps(UNullRenderDevice *InDevice) : Device(InDevice) {}
    virtual void VirtualSlot0();

    UNullRenderDevice *Device;
    INT unk_8;
};

class FRenderInterface {
public:
    FRenderInterface() : unk_4(0), unk_8(0), unk_1c(0) {}
    virtual void VirtualSlot0();

    INT unk_4;
    INT unk_8;
    BYTE unk_c[0x14 - 0xc];
    FNullRenderCaps *Caps;
    INT unk_18;
    INT unk_1c;
};

// The render interface of the null device (vtable 0x10c0b718).
class FNullRenderInterface : public FRenderInterface {
public:
    FNullRenderInterface(UNullRenderDevice *Device) : unk_28(Device) { Caps = &unk_28; }
    virtual void VirtualSlot0();

    BYTE unk_20[0x28 - 0x20];
    FNullRenderCaps unk_28;
};

// The render device that draws nothing.
class UNullRenderDevice : public URenderDevice {
public:
    UNullRenderDevice() : RenderInterface(this), unk_f0(1), unk_f4(0), unk_f8(0) {}
    virtual ~UNullRenderDevice();
    static void InternalConstructor(void *Storage);

    FNullRenderInterface RenderInterface;
    TArray<BYTE> unk_e4;
    INT unk_f0;
    INT unk_f4;
    INT unk_f8;
};

// UVertMeshInstance::InternalConstructor
void UVertMeshInstance::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UVertMeshInstance;
}

// UStaticMeshInstance::InternalConstructor
void UStaticMeshInstance::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UStaticMeshInstance;
}

// UNullRenderDevice::InternalConstructor
void UNullRenderDevice::InternalConstructor(void *Storage)
{
    new ((EInternal *)Storage) UNullRenderDevice;
}

// Scaffolding for the link, not part of the unit.
void Escape(void (*Function)(void *));
void Driver_EngineClassConstructors()
{
    Escape(&UVertMeshInstance::InternalConstructor);
    Escape(&UStaticMeshInstance::InternalConstructor);
    Escape(&UNullRenderDevice::InternalConstructor);
}
