// keyframes.cpp -- the keyframes of each kind of content
#include "key_states.h"
#include "contents.h"
#include "../../unreal_types.h"

// PackMgmKeyframeColor
static inline DWORD PackMgmKeyframeColor(INT Alpha, INT Red, INT Green, INT Blue)
{
    return ((((DWORD)Alpha << 8 | Red) << 8 | Green) << 8) | Blue;
}

// PackColor
static inline DWORD PackColor(BYTE Alpha, BYTE Red, BYTE Green, BYTE Blue)
{
    return ((((DWORD)Alpha << 8 | Red) << 8 | Green) << 8) | Blue;
}

// MixFloat
static inline FLOAT MixFloat(FLOAT From, FLOAT To, const MgmKeyInterpolation &Blend)
{
    return GMgmInterpolator->Mix(From, To, Blend);
}

// MixInt
static inline INT MixInt(INT From, INT To, const MgmKeyInterpolation &Blend)
{
    return (INT)GMgmInterpolator->Mix(From, To, Blend);
}

// MgmKeyframe::GetRotation
FLOAT MgmKeyframe::GetRotation() const
{
    return Rotation;
}

// MgmKeyframe::SetRotation
void MgmKeyframe::SetRotation(FLOAT Value)
{
    Rotation = Value;
}

// MgmPositionKeyframe::GetPosition
void MgmPositionKeyframe::GetPosition(MgmPoint &Out) const
{
    Out.X = Position.X;
    Out.Y = Position.Y;
}

// MgmPositionKeyframe::SetPosition
void MgmPositionKeyframe::SetPosition(const MgmPoint &In)
{
    Position.X = In.X;
    Position.Y = In.Y;
}

// MgmPositionKeyframe::CopyFrom
void MgmPositionKeyframe::CopyFrom(const MgmKeyframe &Other)
{
    const MgmPositionKeyframe &Source = static_cast<const MgmPositionKeyframe &>(Other);
    Rotation = Source.Rotation;
    StateColor = Source.StateColor;
    Position.X = Source.Position.X;
    Position.Y = Source.Position.Y;
}

// MgmPositionKeyframe::Translate
void MgmPositionKeyframe::Translate(const MgmPositionKeyframe &Offset)
{
    Position.X += Offset.Position.X;
    Position.Y += Offset.Position.Y;
}

// MgmRectKeyframe::GetPosition
void MgmRectKeyframe::GetPosition(MgmPoint &Position) const
{
    Position.X = Region.Left;
    Position.Y = Region.Top;
}

// MgmRectKeyframe::SetPosition
void MgmRectKeyframe::SetPosition(const MgmPoint &Position)
{
    Region.SetPosition(Position);
}

// MgmRectKeyframe::CopyFrom
void MgmRectKeyframe::CopyFrom(const MgmKeyframe &Other)
{
    const MgmRectKeyframe &Source = static_cast<const MgmRectKeyframe &>(Other);
    Rotation = Source.Rotation;
    StateColor = Source.StateColor;
    Region.Left = Source.Region.Left;
    Region.Right = Source.Region.Right;
    Region.Top = Source.Region.Top;
    Region.Bottom = Source.Region.Bottom;
}

// MgmRectKeyframe::Translate
void MgmRectKeyframe::Translate(const MgmPositionKeyframe &Offset)
{
    Region.Translate(Offset.Position.X, Offset.Position.Y);
}

// MgmImageKeyframe::CopyFrom
void MgmImageKeyframe::CopyFrom(const MgmKeyframe &Other)
{
    const MgmImageKeyframe &Source = static_cast<const MgmImageKeyframe &>(Other);
    MgmRectKeyframe::CopyFrom(Other);
    RotationCenter.X = Source.RotationCenter.X;
    RotationCenter.Y = Source.RotationCenter.Y;
    Tiling.X = Source.Tiling.X;
    Tiling.Y = Source.Tiling.Y;
    Offset.X = Source.Offset.X;
    Offset.Y = Source.Offset.Y;
    Color[0] = Source.Color[0];
    Color[1] = Source.Color[1];
    Color[2] = Source.Color[2];
    Color[3] = Source.Color[3];
}

// MgmImageKeyframe::MgmImageKeyframe
MgmImageKeyframe::MgmImageKeyframe()
{
    RotationCenter.X = 5;
    RotationCenter.Y = 5;
    Tiling.X = 1.0f;
    Tiling.Y = 1.0f;
    Offset.X = 0.0f;
    Offset.Y = 0.0f;
    Color[0] = 0xffffffff;
    Color[1] = 0xffffffff;
    Color[2] = 0xffffffff;
    Color[3] = 0xffffffff;
}

// MgmImageKeyframe::Interpolate
void MgmImageKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    MgmRectKeyframe::Interpolate(Blend);
    const MgmImageKeyframe &From = static_cast<const MgmImageKeyframe &>(*Blend.From);
    const MgmImageKeyframe &To = static_cast<const MgmImageKeyframe &>(*Blend.To);
    RotationCenter.X = (short)GMgmInterpolator->Mix(From.RotationCenter.X, To.RotationCenter.X, Blend);
    RotationCenter.Y = (short)GMgmInterpolator->Mix(From.RotationCenter.Y, To.RotationCenter.Y, Blend);
    Tiling.X = GMgmInterpolator->Mix(From.Tiling.X, To.Tiling.X, Blend);
    Tiling.Y = GMgmInterpolator->Mix(From.Tiling.Y, To.Tiling.Y, Blend);
    Offset.X = GMgmInterpolator->Mix(From.Offset.X, To.Offset.X, Blend);
    Offset.Y = GMgmInterpolator->Mix(From.Offset.Y, To.Offset.Y, Blend);

    for (INT i = 0; i < 4; ++i) {
        FLOAT FromChannel = From.Color[i] & 0xff;
        FLOAT ToChannel = To.Color[i] & 0xff;
        INT Blue = (INT)GMgmInterpolator->Mix(FromChannel, ToChannel, Blend);
        FromChannel = (From.Color[i] & 0xff00) >> 8;
        ToChannel = (To.Color[i] & 0xff00) >> 8;
        INT Green = (INT)GMgmInterpolator->Mix(FromChannel, ToChannel, Blend);
        FromChannel = (From.Color[i] & 0xff0000) >> 16;
        ToChannel = (To.Color[i] & 0xff0000) >> 16;
        INT Red = (INT)GMgmInterpolator->Mix(FromChannel, ToChannel, Blend);
        FromChannel = (From.Color[i] & 0xff000000) >> 24;
        ToChannel = (To.Color[i] & 0xff000000) >> 24;
        INT Alpha = (INT)GMgmInterpolator->Mix(FromChannel, ToChannel, Blend);
        Color[i] = PackMgmKeyframeColor(Alpha, Red, Green, Blue);
    }
}

// MgmKeyframe::Interpolate
void MgmKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    const MgmKeyframe &FromFrame = *Blend.From;
    const MgmKeyframe &ToFrame = *Blend.To;
    Rotation = GMgmInterpolator->Mix(FromFrame.Rotation, ToFrame.Rotation, Blend);
    const DWORD From = FromFrame.StateColor;
    const DWORD To = ToFrame.StateColor;
    BYTE Blue = (BYTE)(GMgmInterpolator->Mix(From & 0xff, To & 0xff, Blend) + 0.5f);
    BYTE Green = (BYTE)(GMgmInterpolator->Mix((From >> 8) & 0xff, (To >> 8) & 0xff, Blend) + 0.5f);
    BYTE Red = (BYTE)(GMgmInterpolator->Mix((From >> 16) & 0xff, (To >> 16) & 0xff, Blend) + 0.5f);
    BYTE Alpha = (BYTE)(GMgmInterpolator->Mix(From >> 24, To >> 24, Blend) + 0.5f);
    StateColor = PackMgmKeyframeColor(Alpha, Red, Green, Blue);
}

// MgmPositionKeyframe::Interpolate
void MgmPositionKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    MgmKeyframe::Interpolate(Blend);
    const MgmPositionKeyframe &From = static_cast<const MgmPositionKeyframe &>(*Blend.From);
    const MgmPositionKeyframe &To = static_cast<const MgmPositionKeyframe &>(*Blend.To);
    Position.X = (short)GMgmInterpolator->Mix(From.Position.X, To.Position.X, Blend);
    Position.Y = (short)GMgmInterpolator->Mix(From.Position.Y, To.Position.Y, Blend);
}

// MgmRectKeyframe::Interpolate
void MgmRectKeyframe::Interpolate(const MgmKeyInterpolation &Blend)
{
    MgmKeyframe::Interpolate(Blend);
    const MgmRectKeyframe &From = static_cast<const MgmRectKeyframe &>(*Blend.From);
    const MgmRectKeyframe &To = static_cast<const MgmRectKeyframe &>(*Blend.To);
    Region.Left = (short)GMgmInterpolator->Mix(From.Region.Left, To.Region.Left, Blend);
    Region.Right = (short)GMgmInterpolator->Mix(From.Region.Right, To.Region.Right, Blend);
    Region.Top = (short)GMgmInterpolator->Mix(From.Region.Top, To.Region.Top, Blend);
    Region.Bottom = (short)GMgmInterpolator->Mix(From.Region.Bottom, To.Region.Bottom, Blend);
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

// MgmTextKeyframe::MgmTextKeyframe
MgmTextKeyframe::MgmTextKeyframe()
    : TextColor(0xffffffff), ShadowColor(0xffffffff), Height(10.0f), ShadowOffsetX(0),
      ShadowOffsetY(0), Leading(10), Tracking(0), OffsetY(0), ScrollOffset(0)
{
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

// MgmIndependentTiming::Start
void MgmIndependentTiming::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->Tick(DeltaSeconds);
}

// MgmIndependentTiming::Advance
void MgmIndependentTiming::Advance(FLOAT *Seconds, bool *bPlaying, MgmArea *Area, FLOAT DeltaSeconds)
{
    Area->SetPlaying(*bPlaying);
    Area->SetTime(*Seconds, false);
    Area->Tick(DeltaSeconds);
    *Seconds = Area->Time;
    *bPlaying = Area->Playing;
}

// MgmSynchronizedTiming::SetPlaying
void MgmSynchronizedTiming::SetPlaying(MgmArea *Area, bool bValue)
{
    Area->SetPlaying(bValue);
}

// MgmSynchronizedTiming::SetTime
void MgmSynchronizedTiming::SetTime(MgmArea *Area, FLOAT Seconds)
{
    Area->SetTime(Seconds, true);
}

// MgmSynchronizedTiming::Start
void MgmSynchronizedTiming::Start(MgmArea *Area, FLOAT Seconds, FLOAT DeltaSeconds)
{
    Area->SetTime(Seconds, true);
}
