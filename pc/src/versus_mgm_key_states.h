// versus_mgm_key_states.h -- the animated states of what a Magma area shows
#ifndef VERSUS_MGM_KEY_STATES_H
#define VERSUS_MGM_KEY_STATES_H

#include "versus_mgm_interpolator.h"
#include "versus_mgm_visitor.h"

// Every keyframe of a menu file has a ROTATION and a STATECOLOR.
class MgmKeyframe : public MgmInterface {
public:
    MgmKeyframe() : Rotation(0.0f), StateColor(0xffffffff) {}
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset) = 0;
    virtual void GetPosition(MgmPoint &Out) const = 0;
    virtual void SetPosition(const MgmPoint &In) = 0;
    virtual void SetRotation(FLOAT Value);
    virtual FLOAT GetRotation() const;

    FLOAT Rotation;
    DWORD StateColor;
};

// Vtable at VA 0x10bf0c84.
class MgmPositionKeyframe : public MgmKeyframe {
public:
    MgmPositionKeyframe()
    {
        Position.X = 0;
        Position.Y = 0;
    }
    MgmPositionKeyframe(const MgmPoint &InPosition) : Position(InPosition) {}
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Out) const;
    virtual void SetPosition(const MgmPoint &In);

    MgmPoint Position;
};

// Vtable at VA 0x10bf0ca8.
class MgmRectKeyframe : public MgmKeyframe {
public:
    MgmRectKeyframe() : Region(0, 20, 20, 0) {}
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);
    virtual void Translate(const MgmPositionKeyframe &Offset);
    virtual void GetPosition(MgmPoint &Out) const;
    virtual void SetPosition(const MgmPoint &In);

    MgmImageRegion Region;
};

// The state of a text, with the attributes a menu file gives it. The tracking between two
// characters is in thousandths of the line height. Vtable at VA 0x10bf150c.
class MgmTextKeyframe : public MgmRectKeyframe {
public:
    MgmTextKeyframe();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);

    void SetHeight(FLOAT InHeight) { Height = InHeight; }

    DWORD TextColor;
    DWORD ShadowColor;
    FLOAT Height;
    signed char ShadowOffsetX;
    signed char ShadowOffsetY;
    INT Leading;
    INT Tracking;
    FLOAT OffsetY;
    INT ScrollOffset;
};

struct MgmAxisPair {
    FLOAT X, Y;
};

// The state of an image: a rotation center, a tiling, an offset and four corner colors. Vtable
// at VA 0x10bf0efc.
class MgmImageKeyframe : public MgmRectKeyframe {
public:
    MgmImageKeyframe();
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);

    void SetRotationCenter(short X, short Y)
    {
        RotationCenter.X = X;
        RotationCenter.Y = Y;
    }

    MgmPoint RotationCenter;
    MgmAxisPair Tiling;
    MgmAxisPair Offset;
    DWORD Color[4];
};

#endif
