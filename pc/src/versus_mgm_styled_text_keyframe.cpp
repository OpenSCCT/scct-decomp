// versus_mgm_styled_text_keyframe.cpp -- copies and blends the Magma text keyframe

#include "unreal_types.h"
#include "versus_mgm_keyframes.h"

// The keyframe of a text: vtable at VA 0x10bf150c. Its constructor is at 0x2ab090.
class MgmStyledTextKeyframe : public MgmRectKeyframe {
public:
    virtual void Interpolate(const MgmKeyInterpolation &Blend);
    virtual void CopyFrom(const MgmKeyframe &Other);

    DWORD unk_14;
    DWORD unk_18;
    FLOAT unk_1c;
    signed char unk_20;
    signed char unk_21;
    INT unk_24;
    INT unk_28;
    FLOAT unk_2c;
    INT unk_30;
};

static inline DWORD PackColor(BYTE Alpha, BYTE Red, BYTE Green, BYTE Blue)
{
    return ((((DWORD)Alpha << 8 | Red) << 8 | Green) << 8) | Blue;
}

static inline FLOAT MixFloat(FLOAT From, FLOAT To, const MgmKeyInterpolation &Blend)
{
    return GMgmInterpolator->Mix(From, To, Blend);
}

static inline INT MixInt(INT From, INT To, const MgmKeyInterpolation &Blend)
{
    return (INT)GMgmInterpolator->Mix(From, To, Blend);
}

// MgmStyledTextKeyframe::Interpolate
void MgmStyledTextKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    MgmRectKeyframe::Interpolate(Blend);
    const MgmStyledTextKeyframe &From = static_cast<const MgmStyledTextKeyframe &>(*Blend.From);
    const MgmStyledTextKeyframe &To = static_cast<const MgmStyledTextKeyframe &>(*Blend.To);
    DWORD FromColor, ToColor;
    BYTE Blue, Green, Red, Alpha;
    FromColor = From.unk_14;
    ToColor = To.unk_14;
    Blue = (BYTE)GMgmInterpolator->Mix(FromColor & 0xff, ToColor & 0xff, Blend);
    Green = (BYTE)GMgmInterpolator->Mix((FromColor >> 8) & 0xff, (ToColor >> 8) & 0xff, Blend);
    Red = (BYTE)GMgmInterpolator->Mix((FromColor >> 16) & 0xff, (ToColor >> 16) & 0xff, Blend);
    Alpha = (BYTE)GMgmInterpolator->Mix(FromColor >> 24, ToColor >> 24, Blend);
    unk_14 = PackColor(Alpha, Red, Green, Blue);
    FromColor = From.unk_18;
    ToColor = To.unk_18;
    Blue = (BYTE)GMgmInterpolator->Mix(FromColor & 0xff, ToColor & 0xff, Blend);
    Green = (BYTE)GMgmInterpolator->Mix((FromColor >> 8) & 0xff, (ToColor >> 8) & 0xff, Blend);
    Red = (BYTE)GMgmInterpolator->Mix((FromColor >> 16) & 0xff, (ToColor >> 16) & 0xff, Blend);
    Alpha = (BYTE)GMgmInterpolator->Mix(FromColor >> 24, ToColor >> 24, Blend);
    unk_18 = PackColor(Alpha, Red, Green, Blue);
    unk_1c = MixFloat(From.unk_1c, To.unk_1c, Blend);
    unk_20 = (signed char)GMgmInterpolator->Mix(From.unk_20, To.unk_20, Blend);
    unk_21 = (signed char)GMgmInterpolator->Mix(From.unk_21, To.unk_21, Blend);
    unk_2c = MixFloat(From.unk_2c, To.unk_2c, Blend);
    unk_30 = MixInt(From.unk_30, To.unk_30, Blend);
    unk_24 = MixInt(From.unk_24, To.unk_24, Blend);
    unk_28 = MixInt(From.unk_28, To.unk_28, Blend);
}

// MgmStyledTextKeyframe::CopyFrom
void MgmStyledTextKeyframe::CopyFrom(const MgmKeyframe &Other)
{
    const MgmStyledTextKeyframe &Source = static_cast<const MgmStyledTextKeyframe &>(Other);
    Rotation = Source.Rotation;
    StateColor = Source.StateColor;
    Region.Left = Source.Region.Left;
    Region.Right = Source.Region.Right;
    Region.Top = Source.Region.Top;
    Region.Bottom = Source.Region.Bottom;
    unk_14 = Source.unk_14;
    unk_18 = Source.unk_18;
    unk_1c = Source.unk_1c;
    unk_20 = Source.unk_20;
    unk_21 = Source.unk_21;
    unk_2c = Source.unk_2c;
    unk_30 = Source.unk_30;
    unk_24 = Source.unk_24;
    unk_28 = Source.unk_28;
}
