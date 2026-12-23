// versus_mgm_styled_text_keyframe.cpp -- copies and blends the Magma text keyframe

#include "unreal_types.h"
#include "versus_mgm_key_states.h"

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

// MgmTextKeyframe::Interpolate
void MgmTextKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    MgmRectKeyframe::Interpolate(Blend);
    const MgmTextKeyframe &From = static_cast<const MgmTextKeyframe &>(*Blend.From);
    const MgmTextKeyframe &To = static_cast<const MgmTextKeyframe &>(*Blend.To);
    DWORD FromColor, ToColor;
    BYTE Blue, Green, Red, Alpha;
    FromColor = From.TextColor;
    ToColor = To.TextColor;
    Blue = (BYTE)GMgmInterpolator->Mix(FromColor & 0xff, ToColor & 0xff, Blend);
    Green = (BYTE)GMgmInterpolator->Mix((FromColor >> 8) & 0xff, (ToColor >> 8) & 0xff, Blend);
    Red = (BYTE)GMgmInterpolator->Mix((FromColor >> 16) & 0xff, (ToColor >> 16) & 0xff, Blend);
    Alpha = (BYTE)GMgmInterpolator->Mix(FromColor >> 24, ToColor >> 24, Blend);
    TextColor = PackColor(Alpha, Red, Green, Blue);
    FromColor = From.ShadowColor;
    ToColor = To.ShadowColor;
    Blue = (BYTE)GMgmInterpolator->Mix(FromColor & 0xff, ToColor & 0xff, Blend);
    Green = (BYTE)GMgmInterpolator->Mix((FromColor >> 8) & 0xff, (ToColor >> 8) & 0xff, Blend);
    Red = (BYTE)GMgmInterpolator->Mix((FromColor >> 16) & 0xff, (ToColor >> 16) & 0xff, Blend);
    Alpha = (BYTE)GMgmInterpolator->Mix(FromColor >> 24, ToColor >> 24, Blend);
    ShadowColor = PackColor(Alpha, Red, Green, Blue);
    Height = MixFloat(From.Height, To.Height, Blend);
    ShadowOffsetX = (signed char)GMgmInterpolator->Mix(From.ShadowOffsetX, To.ShadowOffsetX, Blend);
    ShadowOffsetY = (signed char)GMgmInterpolator->Mix(From.ShadowOffsetY, To.ShadowOffsetY, Blend);
    OffsetY = MixFloat(From.OffsetY, To.OffsetY, Blend);
    ScrollOffset = MixInt(From.ScrollOffset, To.ScrollOffset, Blend);
    Leading = MixInt(From.Leading, To.Leading, Blend);
    Tracking = MixInt(From.Tracking, To.Tracking, Blend);
}

// MgmTextKeyframe::CopyFrom
void MgmTextKeyframe::CopyFrom(const MgmKeyframe &Other)
{
    const MgmTextKeyframe &Source = static_cast<const MgmTextKeyframe &>(Other);
    Rotation = Source.Rotation;
    StateColor = Source.StateColor;
    Region.Left = Source.Region.Left;
    Region.Right = Source.Region.Right;
    Region.Top = Source.Region.Top;
    Region.Bottom = Source.Region.Bottom;
    TextColor = Source.TextColor;
    ShadowColor = Source.ShadowColor;
    Height = Source.Height;
    ShadowOffsetX = Source.ShadowOffsetX;
    ShadowOffsetY = Source.ShadowOffsetY;
    OffsetY = Source.OffsetY;
    ScrollOffset = Source.ScrollOffset;
    Leading = Source.Leading;
    Tracking = Source.Tracking;
}
