// versus_null_render_device_methods.cpp -- what the null render device does when it is used
//
// The device keeps one block of memory. Vertex and index streams are written into it, so the
// data is fetched as it would be for a real device. Members and methods named after an offset or
// an address are not identified.
#include "versus_build.h"
#include "unreal_object.h"

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag);
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag);
    virtual void Free(void *Original);
};

extern FMalloc *GMalloc;

class FArray {
public:
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize);
    void Empty()
    {
        ArrayNum = 0;
        if (Data) {
            GMalloc->Free(Data);
            Data = 0;
            ArrayMax = 0;
        }
    }

protected:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;
};

template <class T> class TArray : public FArray {
public:
    T &operator()(INT Index) { return ((T *)Data)[Index]; }
    INT Add(INT Count) { return FArray::Add(Count, sizeof(T)); }
};

// A stream of vertices or indices. The names of its methods are invented.
class FRenderStream {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual INT GetSize();                  // slot 3, vtable offset +0x0c
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void VirtualSlot6();
    virtual void GetStreamData(void *Dest); // slot 7, vtable offset +0x1c
};

class UViewport : public UObject {
public:
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();
    virtual void VirtualSlot28();
    virtual void VirtualSlot29();
    virtual void VirtualSlot30();
    virtual void VirtualSlot31();
    virtual void VirtualSlot32();
    virtual void VirtualSlot33();
    virtual void VirtualSlot34();
    virtual void VirtualSlot35();
    virtual void VirtualSlot36();
    virtual void VirtualSlot37();
    virtual void VirtualSlot38();
    virtual void UnkVirtual_9c(INT Option, INT X, INT Y, INT Option4);
};

class UNullRenderDevice : public UObject {
public:
    UBOOL UnkFunc_1099eae0();
    UBOOL UnkFunc_1099eb30(UViewport *Viewport, INT X, INT Y, INT Option4, INT Option5,
                           INT Option6);

    BYTE unk_28[0xe4 - 0x28];
    TArray<BYTE> unk_e4;
};

class FNullRenderInterface {
public:
    BYTE unk_0[0x2c];
    UNullRenderDevice *Device;
};

class FNullRenderCaps {
public:
    INT UnkFunc_109af5d0(FNullRenderInterface *Interface, INT Option2, FRenderStream *Stream);
};

// UNullRenderDevice::UnkFunc_1099eae0 -- makes the block of memory 64 kilobytes
UBOOL UNullRenderDevice::UnkFunc_1099eae0()
{
    unk_e4.Empty();
    unk_e4.Add(0x10000);
    return 1;
}

// UNullRenderDevice::UnkFunc_1099eb30 -- tells the viewport its size
UBOOL UNullRenderDevice::UnkFunc_1099eb30(UViewport *Viewport, INT X, INT Y, INT Option4,
                                          INT Option5, INT Option6)
{
    Viewport->UnkVirtual_9c(0x10, X, Y, 1);
    return 1;
}

// FNullRenderCaps::UnkFunc_109af5d0 -- writes a stream into the device's block
INT FNullRenderCaps::UnkFunc_109af5d0(FNullRenderInterface *Interface, INT Option2,
                                      FRenderStream *Stream)
{
    UNullRenderDevice *Device = Interface->Device;
    if (Stream->GetSize() > Device->unk_e4.Num())
        Device->unk_e4.Add(Stream->GetSize() - Device->unk_e4.Num());
    Stream->GetStreamData(&Device->unk_e4(0));
    return 0;
}
