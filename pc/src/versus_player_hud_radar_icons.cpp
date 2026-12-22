// versus_player_hud_radar_icons.cpp -- places the icon of one pawn on the radar
#include "versus_hud_page_screens.h"

extern "C" double __cdecl sqrt(double);
extern "C" double __cdecl cos(double);
extern "C" double __cdecl tan(double);
extern "C" double __cdecl atan(double);
extern "C" double __cdecl fabs(double);
#pragma intrinsic(sqrt, cos, tan, atan, fabs)

static inline FLOAT appSqrt(FLOAT Value) { return (FLOAT)sqrt(Value); }
static inline FLOAT appCos(FLOAT Angle) { return (FLOAT)cos(Angle); }
static inline FLOAT appTan(FLOAT Angle) { return (FLOAT)tan(Angle); }
static inline FLOAT appAtan(FLOAT Value) { return (FLOAT)atan(Value); }
static inline FLOAT Abs(FLOAT Value) { return (FLOAT)fabs(Value); }

#define PI (3.1415926535897932)

extern const FLOAT RadarRadius;    // 0x10be0f94: 49, in radar texels
extern const FLOAT RadarScale;     // 0x10be0f98: 1 / 44, radar texels per world unit

// MgmPlayerHud::PositionRadarIcons
bool MgmPlayerHud::PositionRadarIcons(MgmChild *Icon, MgmChild *Higher, MgmChild *Lower,
                                      MgmChild *Arrow, FVector Location, FLOAT Sine, FLOAT Cosine)
{
    bool bShown = false;
    MgmPoint Position;
    MgmImageRegion Bounds;
    Bounds.Right = 0;
    Bounds.Top = 0;
    Bounds.Bottom = 0;
    if (Pawn) {
        FLOAT DeltaX = (Location.X - Pawn->Location.X) * RadarScale;
        FLOAT DeltaY = (Location.Y - Pawn->Location.Y) * RadarScale;
        FLOAT DeltaZ = (Location.Z - Pawn->Location.Z) * RadarScale;
        FLOAT X = DeltaX * Cosine - DeltaY * Sine;
        FLOAT Y = DeltaX * Sine + DeltaY * Cosine;
        if (Abs(X) > RadarRadius || Abs(Y) > RadarRadius || appSqrt(Y * Y + X * X) > RadarRadius) {
            Icon->Visible = 0;
            Higher->Visible = 0;
            Lower->Visible = 0;
            if (Arrow) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Arrow->Content)->Area;
                Area->GetBounds(Bounds);
                MgmChild *Pointer = FindMgmChild(Area, "Arrow");
                MgmKeyframe *ArrowKey = Pointer->Content->Keyframe;
                MgmKeyframe *Keyframe = Arrow->Content->Keyframe;
                if (!Arrow->Visible) {
                    Area->SetTime(0, 1);
                    Area->SetPlaying(1);
                }
                Arrow->Visible = 1;
                FLOAT Angle = appAtan(Abs(Y) / Abs(X));
                INT SignX = X > 0.0f ? 1 : -1;
                FLOAT ArrowX = appCos(Angle) * RadarRadius;
                ArrowX = ArrowX * SignX;
                INT SignY = Y > 0.0f ? 1 : -1;
                FLOAT Width = Abs(ArrowX);
                FLOAT Slope = appTan(Angle);
                FLOAT ArrowY = Width * Slope * SignY;
                Position.X = static_cast<short>(ArrowX + 75.0f - (Bounds.Right - Bounds.Left) / 2);
                Position.Y = static_cast<short>(ArrowY + 11.0f - (Bounds.Bottom - Bounds.Top) / 2);
                FLOAT Degrees = Angle * 180.0f;
                Angle = Abs(Degrees * (FLOAT)(1.0 / PI));
                if (ArrowX < 0.0f)
                    Angle = 90.0f - Angle + 90.0f;
                if (ArrowY < 0.0f)
                    Angle = -Angle;
                ArrowKey->SetRotation(Angle);
                Keyframe->SetPosition(Position);
                bShown = true;
            }
        } else {
            MgmKeyframe *Keyframe;
            if (Arrow)
                Arrow->Visible = 0;
            if (DeltaZ < -2.0f) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Lower->Content)->Area;
                Area->GetBounds(Bounds);
                Keyframe = Lower->Content->Keyframe;
                if (!Lower->Visible) {
                    Area->SetFrame(0, 1);
                    Area->SetPlaying(1);
                }
                Icon->Visible = 0;
                Higher->Visible = 0;
                Lower->Visible = 1;
            } else if (DeltaZ > 7.0f) {
                MgmArea *Area = static_cast<MgmAreaContent *>(Higher->Content)->Area;
                Area->GetBounds(Bounds);
                Keyframe = Higher->Content->Keyframe;
                if (!Higher->Visible) {
                    Area->SetFrame(0, 1);
                    Area->SetPlaying(1);
                }
                Icon->Visible = 0;
                Higher->Visible = 1;
                Lower->Visible = 0;
            } else {
                MgmArea *Area = static_cast<MgmAreaContent *>(Icon->Content)->Area;
                Area->GetBounds(Bounds);
                Keyframe = Icon->Content->Keyframe;
                if (!Icon->Visible) {
                    Area->SetFrame(0, 1);
                    Area->SetPlaying(1);
                }
                Icon->Visible = 1;
                Higher->Visible = 0;
                Lower->Visible = 0;
            }
            bShown = true;
            Position.X = static_cast<short>(X + 75.0f);
            Position.Y = static_cast<short>(Y + 11.0f);
            Keyframe->SetPosition(Position);
        }
    }
    return bShown;
}
