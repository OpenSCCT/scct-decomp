// versus_player_hud_gauge.cpp -- the health gauge and its poison overlay
#include "versus_hud_page_actors.h"
#include "versus_player_hud_classes.h"

extern "C" int __cdecl abs(int);
#pragma intrinsic(abs)

// MgmArea::SetFrame
inline void MgmArea::SetFrame(INT Frame, bool bUpdate)
{
    SetTime(Frame * MillisecondsPerFrame * 0.001f, bUpdate);
}

// FAKEMATCH: the original is an accessor of MgmInterpolator, whose first member is the sample count
static inline INT GetSampleCount(const MgmInterpolator &Interpolator)
{
    return *reinterpret_cast<const INT *>(&Interpolator);
}

// GetRegionPosition: the top left corner of a region
static inline void GetRegionPosition(const MgmImageRegion &Region, MgmPoint &Position)
{
    Position.X = Region.Left;
    Position.Y = Region.Top;
}

// RegionHeight
static inline INT RegionHeight(const MgmImageRegion &Region)
{
    return Region.Bottom - Region.Top;
}

// SetRegionHeight
static inline void SetRegionHeight(MgmImageRegion &Region, short Height)
{
    Region.Bottom = Region.Top + Height;
}

// MgmPlayerHud::UpdateGauge: the bar shows the health at once, its two end pieces glide from the
// last value to the new one
void MgmPlayerHud::UpdateGauge()
{
    if (Controller->Pawn) {
        MgmPoint Bar, Left, Right;
        INT Health = Controller->Pawn->Health;
        if (Health < 0)
            Health = 0;
        FLOAT Target = Health;
        FLOAT Value;
        if (Health != ReferenceGaugeValue) {
            if (GaugeSample == 0)
                GaugeInterpolator.BuildTables(abs(INT(Health - ReferenceGaugeValue)) * 2);
            FLOAT Weight = abs(INT(1.0f - GaugeInterpolator.GetCoefficient(
                MGMINTERP_CircleDecel, GaugeSample++)));
            Value = Weight * (ReferenceGaugeValue - Health) + Health;
        } else {
            Value = Health;
        }
        GetRegionPosition(*GaugeBar, Bar);
        GetRegionPosition(*GaugeLeft, Left);
        GetRegionPosition(*GaugeRight, Right);
        Bar.Y = static_cast<short>(GaugeHeight - ((Target * GaugeHeight) * 0.01f));
        FLOAT Height = GaugeHeight - ((Value * GaugeHeight) * 0.01f);
        Left.Y = static_cast<short>(Height - RegionHeight(*GaugeLeft) / 2);
        Right.Y = static_cast<short>(Height - RegionHeight(*GaugeLeft) / 2);
        Left.Y += 4;
        Bar.Y += 4;
        Right.Y += 4;
        if (Bar.Y > GaugeHeight) {
            Bar.Y = static_cast<short>(GaugeHeight);
            Left.Y = static_cast<short>(GaugeHeight - RegionHeight(*GaugeLeft) / 2);
            Right.Y = static_cast<short>(GaugeHeight - RegionHeight(*GaugeRight) / 2);
        }
        SetRegionHeight(*GaugeBar, static_cast<short>(GaugeHeight - Bar.Y));
        GaugeBar->SetPosition(Bar);
        GaugeLeft->SetPosition(Left);
        GaugeRight->SetPosition(Right);
        if (GaugeSample >= GetSampleCount(GaugeInterpolator)) {
            ReferenceGaugeValue = Health;
            GaugeSample = 0;
        }

        if (Pawn->bPoisonned) {
            if (!PoisonGauge->Visible) {
                PoisonGauge->SetVisible(1, 1);
                PoisonGauge->SetFrame(1, 1);
                PoisonGauge->SetPlaying(1);
            }
        } else if (PoisonGauge->Visible) {
            PoisonGauge->SetVisible(0, 1);
        }
    }
}
