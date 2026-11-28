#ifndef VERSUS_MERC_HUD_H
#define VERSUS_MERC_HUD_H

#include "versus_spy_hud.h"

struct MgmHudBackpack {
    MgmArea *Page;
    FString Labels[4];
    MgmTextContent *Text[4];
    MgmImageContent *Icons[4];
};

class MercHud : public MgmPlayerHud {
public:
    DWORD HudState;
    BYTE ShutdownActive;
    INT ShutdownStart;
    INT ShutdownEnd;
    BYTE PerturbationActive;
    MgmArea *Reticule, *WeaponReticule;
    BYTE Unknown2c90[0x2ca4 - 0x2c90];
    MgmChild *SoundUp, *SoundDown;
    MgmArea *Sound[4];
    MgmChild *ReticuleMessageChild;
    MgmTextContent *ReticuleMessageText;
    MgmKeyframe *ReticuleMessageKeyframe;
    FString ReticuleMessage;
    MgmTextContent *AmmoStockText;
    MgmArea *AmmoStock, *MessageAlert;
    MgmArea *InteractionMine;
    TArray<MgmChild *> MineLabels;
    MgmImage *MineButtonImage;
    MgmChild *MineButton;
    INT AlarmCount;
    TArray<MgmChild *> AlarmIcons, AlarmIconsHigher, AlarmIconsLower, AlarmArrows;
    MgmArea *GasMask, *GasGauge, *RespirationMask, *RespirationMask2;
    BYTE Unknown2d3c;
    bool GasMaskActive;
    MgmHudBackpack Backpack[3];
    MgmArea *Droplets, *StickShock2, *StickShock, *Extinguisher;
    INT LastProjectionStop;
    MgmArea *MoveMerc, *Flash;

    virtual void InitResources();
    virtual void CloseScreen();
    virtual void UpdateRadar();
    virtual bool UpdateRadarIcon(FVector Location, FLOAT Sine, FLOAT Cosine, INT Team, INT Index);
    virtual void UpdateMineChoices();
    virtual bool UpdateShutdown();
    virtual bool UpdatePerturbation();
    virtual void UpdateReticule();
    virtual void MercHudSlot36();
    virtual void SetAlertVisible(BYTE Visible);
    virtual void MercHudSlot38();
    virtual void UpdateBackpack();
    virtual void MercHudSlot40();
    virtual void UpdateStickShock();
    virtual bool UpdateExtinguisher();
    virtual void UpdateMovement();
};

#endif
