// spy_hud_energy_gauge.cpp -- the spy's HUD page: the energy gauge

#include "../build.h"
#include "../core/arrays.h"
#include "player_hud_classes.h"
#include "../game/pawn/pawn_action_events.h"

class ASPawnAttaque : public ASBasePawn {
public:
    BYTE UnknownB60[0xb8c - sizeof(ASBasePawn)];
    INT EnergyLevelMax;
    INT EnergyRefillAmount;
    FLOAT EnergyLevel;
};

// GetRegionPosition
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

// SpyHud::UpdateEnergyGauge
void SpyHud::UpdateEnergyGauge()
{
    ASPawnAttaque *Pawn = static_cast<ASPawnAttaque *>(Controller->Pawn);
    if (!Pawn)
        return;

    if (Pawn->EnergyLevelMax > Pawn->EnergyLevel) {
        if (!Energy->Visible)
            Energy->SetVisible(1, 1);

        MgmPoint Bar, Left, Right;
        MgmInterpolator Interpolator;   // NOTE: original only constructs it
        Pawn = static_cast<ASPawnAttaque *>(Controller->Pawn);
        const FLOAT Current = Pawn->EnergyLevel;
        const FLOAT Maximum = static_cast<FLOAT>(Pawn->EnergyLevelMax);
        const FLOAT &GaugeHeight = EnergyGaugeHeight;
        FLOAT Height = GaugeHeight * Current;
        GetRegionPosition(*EnergyGauge, Bar);
        GetRegionPosition(*EnergyLeft, Left);
        GetRegionPosition(*EnergyRight, Right);
        Height /= Maximum;
        Height = EnergyGaugeHeight - Height;
        Bar.Y = static_cast<short>(Height);
        Left.Y = static_cast<short>(Height - RegionHeight(*EnergyLeft) / 2);
        Right.Y = static_cast<short>(Height - RegionHeight(*EnergyLeft) / 2);
        Left.Y += 4;
        Right.Y += 4;
        Bar.Y += 4;
        if (Bar.Y > EnergyGaugeHeight) {
            Bar.Y = static_cast<short>(EnergyGaugeHeight);
            Left.Y = static_cast<short>(EnergyGaugeHeight - RegionHeight(*EnergyLeft) / 2);
            Right.Y = static_cast<short>(EnergyGaugeHeight - RegionHeight(*EnergyLeft) / 2);
        }
        SetRegionHeight(*EnergyGauge, static_cast<short>(EnergyGaugeHeight - Bar.Y));
        EnergyGauge->SetPosition(Bar);
        EnergyLeft->SetPosition(Left);
        EnergyRight->SetPosition(Right);
    } else if (Energy->Visible) {
        Energy->SetVisible(0, 1);
    }
}
