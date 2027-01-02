// magma_interaction_events.h -- the virtual functions of USCMagmaInteraction
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MAGMA_INTERACTION_EVENTS_H
#define CAMPAIGN_MENUS_MAGMA_INTERACTION_EVENTS_H

#include "menu_manager.h"
#include "../engine/client.h"

// VIEW: part of CMenuManager, to be joined with menu_manager.h
class CMenuManagerProgress : public CMenuManager {
public:
    // The box that shows how far a longer task has got.
    bool EndProgress(bool bStopped, INT Result, INT Option);                        // 0x1d45f0
    bool BeginProgress(INT Kind, const FString &Title, const FString &Text);        // 0x1d9840
    bool BeginWait(const FString &Title, const FString &Text);                      // 0x1d9b30
    void AcceptProgress(INT Option);                                                // 0x1d5a30
    void CancelProgress(INT Option);                                                // 0x1d45e0
    void SetProgress(FLOAT Percent);                                                // 0x1d5a80

    magma::Point GetCursorPosition();                                               // 0x10d740
    DOUBLE &LastClickTime() { return *(DOUBLE *)(unk_d0 + 0x54); }                  // 0x124
};

// VIEW: part of CMenuManager, to be joined with menu_manager.h: two of its virtual functions with their parameters
class CMenuManagerSlots {
public:
    virtual void VirtualSlot0();
    virtual void VirtualSlot1();
    virtual void VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual void VirtualSlot5();
    virtual void Serialize(FArchive &Ar);                                           // 6
    virtual void VirtualSlot7();
    virtual void Tick(FLOAT DeltaTime);                                             // 8
};

// VIEW: part of USCMagmaInteraction, to be joined with magma_interaction.h
class CMagmaInteractionEvents : public USCMagmaInteraction {
public:
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL Load(UEngine *Engine);                                            // 24: 0x10da70
    virtual UBOOL UnLoad();                                                         // 25: 0x10da80
    virtual UBOOL Save();                                                           // 26
    virtual UBOOL Reload();                                                         // 27
    virtual UBOOL VirtualSlot28();
    virtual UBOOL VirtualSlot29();
    virtual UBOOL VirtualSlot30();
    virtual UBOOL VirtualSlot31();
    virtual UBOOL VirtualSlot32();
    virtual UBOOL VirtualSlot33();
    virtual UBOOL VirtualSlot34();
    virtual UBOOL VirtualSlot35();
    virtual UBOOL VirtualSlot36();
    virtual UBOOL VirtualSlot37();
    virtual void ShowEngineError(const FString &Text);                              // 38
    virtual void EndProgress(bool bStopped, INT Result, INT Option);                // 39
    virtual bool BeginProgress(INT Kind, const FString &Title, const FString &Text);    // 40
    virtual bool BeginWait(const FString &Title, const FString &Text);              // 41
    virtual void AcceptProgress(INT Option);                                        // 42
    virtual void CancelProgress(INT Option);                                        // 43
    virtual void SetProgress(FLOAT Percent);                                        // 44
    virtual UBOOL VirtualSlot45();
    virtual UBOOL VirtualSlot46();
    virtual FLOAT GetViewportWidth();                                               // 47
    virtual FLOAT GetViewportHeight();                                              // 48: 0x10e310
    virtual UBOOL VirtualSlot49();
    virtual UBOOL VirtualSlot50();
    virtual UBOOL VirtualSlot51();
    virtual void PostRender(UCanvas *Canvas);                                       // 52
    virtual void Tick(FLOAT DeltaTime);                                             // 53
    virtual UBOOL ProcessKeyType(INT Key);                                          // 54
    virtual UBOOL ProcessKeyEvent(INT Key, INT Action, FLOAT Delta);                // 55
    virtual UBOOL KeyPressed(INT Key, FLOAT Delta);                                 // 56
    virtual UBOOL KeyHeld(INT Key, FLOAT Delta);                                    // 57
    virtual UBOOL KeyReleased(INT Key, FLOAT Delta);                                // 58
    virtual UBOOL AxisMoved(INT Key, FLOAT Delta);                                  // 59

    void execPostRender(FFrame &Stack, void *const Result);
    void execTick(FFrame &Stack, void *const Result);
    void execKeyType(FFrame &Stack, void *const Result);
    void execKeyEvent(FFrame &Stack, void *const Result);

    INT GetPlayerIndex();                                                           // 0x10e240
    APlayerController *GetPlayer();                                                 // 0x10e2a0
    // Gives the point in the world that lies under a point of the screen, and the place of the camera.
    AActor *ScreenToWorld(const FVector &Screen, FVector &World, FVector &Camera);  // 0x10d050, of UInteraction

    CMenuManagerProgress *GetMenus() const { return (CMenuManagerProgress *)m_pMenusManager; }
    // The viewport of the player, or the first one of the client.
    UViewport *GetPlayerViewport() const
    {
        return ViewportOwner ? (UViewport *)ViewportOwner : IMaster->Client->Viewports(0);
    }
};

#endif // CAMPAIGN_MENUS_MAGMA_INTERACTION_EVENTS_H
