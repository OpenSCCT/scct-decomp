#ifndef VERSUS_MGM_CONTENT_H
#define VERSUS_MGM_CONTENT_H

#include "versus_mgm_keyframes.h"

// A child owns this polymorphic object and invokes its deleting destructor.
struct MgmContent {
    MgmKeyframe *Keyframe;
    MgmKeyframe *GetKeyframe() const { return Keyframe; }
    virtual ~MgmContent();
    virtual void ContentSlot1();
    virtual void ContentSlot2();
    virtual void ContentSlot3();
    virtual void GetBounds(MgmImageRegion &Region) const;
    virtual void SetPlaying(BYTE Value);
    virtual void Tick(FLOAT Seconds, FLOAT DeltaSeconds);
    virtual void SetTime(FLOAT Seconds);
};

class MgmArea;

struct MgmAreaContent : MgmContent {
    BYTE UnknownBeforeArea[0x10 - sizeof(MgmContent)];
    MgmArea *Area;
};

class MgmMaterial;

struct MgmImageContent : MgmContent {
    MgmMaterial *Material;
    void SetMaterial(MgmMaterial *Value) { Material = Value; }
    MgmImage *GetImage() const { return static_cast<MgmImage *>(Keyframe); }
};

struct MgmTextContent : MgmContent {
    BYTE Unknown08[4];
    const TCHAR *Text;
    BYTE Unknown10[5];
    BYTE Flags;

    MgmTextKeyframe *GetTextKeyframe() const { return static_cast<MgmTextKeyframe *>(Keyframe); }
    enum { PreserveTextOnReset = 2 };
    void SetExternalText(const TCHAR *Buffer)
    {
        Text = Buffer;
        Flags &= ~PreserveTextOnReset;
    }
};

#endif
