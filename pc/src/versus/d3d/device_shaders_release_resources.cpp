// Item 0255: RVA 0x5ffe0. Releases the Direct3D resources held by a large
// render-device object (fields at 0x30e1c..0x30ea8). The object is most likely
// UD3DRenderDevice (its deleting destructor sits at 0x604e0), but the class
// and member names here are neutral since the layout is not recovered.

#include "../core/windows_iunknown.h"

#define SAFE_RELEASE(p) { if (p) { (p)->Release(); (p) = 0; } }

class UnnamedRenderDevice_5ffe0
{
public:
    char unk_0[0x30e1c];
    IUnknown *Res1c;          // 0x30e1c
    IUnknown *Res20;          // 0x30e20
    IUnknown *Res24;          // 0x30e24
    IUnknown *Res28;          // 0x30e28
    IUnknown *Res2c;          // 0x30e2c
    IUnknown *Res30[4];       // 0x30e30
    IUnknown *Res40;          // 0x30e40
    char unk_30e44[0x30e5c - 0x30e44];
    IUnknown *Res5c;          // 0x30e5c
    IUnknown *Res60;          // 0x30e60
    IUnknown *Res64;          // 0x30e64
    IUnknown *Res68;          // 0x30e68
    IUnknown *Res6c;          // 0x30e6c
    IUnknown *Res70;          // 0x30e70
    IUnknown *Res74;          // 0x30e74
    IUnknown *Res78;          // 0x30e78
    IUnknown *Res7c;          // 0x30e7c
    IUnknown *Res80;          // 0x30e80
    IUnknown *Res84;          // 0x30e84
    IUnknown *Res88;          // 0x30e88
    IUnknown *Res8c;          // 0x30e8c
    IUnknown *Res90;          // 0x30e90
    IUnknown *Res94[2];       // 0x30e94
    char unk_30e9c[0x30ea4 - 0x30e9c];
    IUnknown *Resa4;          // 0x30ea4

    void ReleaseResources();
};

void UnnamedRenderDevice_5ffe0::ReleaseResources()
{
    SAFE_RELEASE(Res1c);
    SAFE_RELEASE(Res20);
    for (int i = 0; i < 4; i++)
        SAFE_RELEASE(Res30[i]);
    SAFE_RELEASE(Res2c);
    SAFE_RELEASE(Resa4);
    SAFE_RELEASE(Res68);
    SAFE_RELEASE(Res6c);
    SAFE_RELEASE(Res70);
    SAFE_RELEASE(Res74);
    SAFE_RELEASE(Res78);
    SAFE_RELEASE(Res7c);
    SAFE_RELEASE(Res80);
    SAFE_RELEASE(Res84);
    SAFE_RELEASE(Res88);
    SAFE_RELEASE(Res28);
    SAFE_RELEASE(Res24);
    SAFE_RELEASE(Res40);
    SAFE_RELEASE(Res5c);
    SAFE_RELEASE(Res60);
    SAFE_RELEASE(Res64);
    SAFE_RELEASE(Res90);
    SAFE_RELEASE(Res8c);
    for (int j = 0; j < 2; j++)
        SAFE_RELEASE(Res94[j]);
}

// Scaffolding for the link, not part of the unit.
void Driver_5ffe0(UnnamedRenderDevice_5ffe0 *D) { D->ReleaseResources(); }
void Driver2_5ffe0(UnnamedRenderDevice_5ffe0 *D) { D->ReleaseResources(); }
