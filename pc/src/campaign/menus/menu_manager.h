// menu_manager.h -- what the three menu interactions have in common: their packages, pages and message box
//
// The names are invented.
#ifndef CAMPAIGN_MENUS_MENU_MANAGER_H
#define CAMPAIGN_MENUS_MENU_MANAGER_H

#include "listeners.h"
#include "magma_interaction.h"
#include "player_profile.h"
#include "../actor/controllers.h"
#include "../magma/page_stack.h"
#include "../magma/package.h"
#include "../sound/audio_subsystem.h"

class CMenuPage;
class CMessageListener;
class COptionListener;

// The two lookups of ActorInputSelector that its own header does not declare yet.
class CInputSelector : public ActorInputSelector {
public:
    APlayerController *GetController(BYTE Player);      // 0x145b50
    UInput *GetInput(BYTE Player);                      // 0x145c10
};

// Hears when a video has ended or was stopped.
class CMovieListener {
public:
    CMovieListener() {}
    virtual void OnStopped(INT Option) {}
    virtual void OnEnded(INT Option) {}
};

// Passes both events on to two members of a page.
template <class T>
class TMovieListener : public CMovieListener {
public:
    typedef void (T::*Function)(INT Option);

    TMovieListener(T *InTarget, Function InEnded) : Target(InTarget), Ended(InEnded) {}
    virtual void OnStopped(INT Option)
    {
        if (Stopped)
            (Target->*Stopped)(Option);
    }
    virtual void OnEnded(INT Option)
    {
        if (Ended)
            (Target->*Ended)(Option);
    }

    T *Target;
    Function Ended;
    Function Stopped;
};

// Plays videos on a page of the menus.
class CMoviePlayer : public magma::PageHandler {
public:
    void SetListener(CMovieListener *Listener);         // 0x1d44a0
    void SetPage(magma::Page *Page);                    // 0x1d56f0
    void Play(const FString &Name, bool Option2, bool Option3, bool Option4, bool Option5);    // 0x1d6330

    BYTE unk_c[0x48 - 0xc];
};

// Vtable at VA 0x110db0c0.
class CMenuManager {
public:
    CMenuManager(USCMagmaInteraction *InInteraction, INT InPlayer);
    virtual ~CMenuManager();
    virtual bool Initialize();
    virtual bool VirtualSlot2();
    virtual void VirtualSlot3();
    virtual void VirtualSlot4();
    virtual bool VirtualSlot5();
    virtual bool VirtualSlot6(INT Option);
    // Name is that of the profile or of the saved game.
    virtual void VirtualSlot7(INT Message, INT Option, const TCHAR *Name);
    virtual void VirtualSlot8() = 0;
    virtual void VirtualSlot9();
    virtual void VirtualSlot10();
    virtual void VirtualSlot11();
    virtual void VirtualSlot12();
    virtual magma::Package *FindPackage(const char *Name);
    virtual UBOOL LoadProfile(const FString &Name);
    virtual void VirtualSlot15();
    virtual void VirtualSlot16();
    virtual void VirtualSlot17();
    virtual void VirtualSlot18();
    virtual void ShowSettings(bool bShow) = 0;
    virtual void VirtualSlot20() = 0;
    virtual void VirtualSlot21() = 0;
    virtual void VirtualSlot22() = 0;
    virtual void VirtualSlot23() = 0;

    USCMagmaInteraction *GetInteraction() const { return Interaction; }
    // The controller and the keys of the player whose menus these are.
    APlayerController *GetController()
    {
        return static_cast<CInputSelector *>(Interaction->GetViewport()->InputSelector)->GetController((BYTE)Player);
    }
    UInput *GetInput()
    {
        return static_cast<CInputSelector *>(Interaction->GetViewport()->InputSelector)->GetInput((BYTE)Player);
    }
    UGameEngine *GetEngine() { return Interaction ? Interaction->GetEngine() : 0; }
    UAudioSubsystem *GetAudio() { return GetEngine() ? GetEngine()->Audio : 0; }

    bool ShowPage(magma::Page *Page, bool bShow, bool bTopLevel, char Priority);    // 0x1d5820
    bool IsTopPage(const char *Name);                                               // 0x1d58d0
    bool IsTopPage(magma::Id Id);                                                   // 0x1d5930
    bool IsTopPage(magma::Page *Page);                                              // 0x1d5970
    magma::PageStack *GetPageStack();                                               // 0x1d4770
    magma::Page *GetTopPage();                                                      // 0x1d4790
    void AddCursor(magma::Page *Page);                                              // 0x1d5cb0
    void ShowBackVideo(bool bShow);                                                 // 0x1d4260
    void SetCursorPosition(const magma::Point &Position);                           // 0x1d5b50
    void SetTyping(bool bTyping);                                                   // 0x1d4650: takes the keys
    void OfferValues(const TArray<FString> &Values, INT Selected, COptionListener *Listener);       // 0x1d7c20
    void AskText(const FString &Text, INT MaxLength, COptionListener *Listener);    // 0x1d9d70
    const TCHAR *GetDefaultProfileName();                                           // 0x1d4ab0
    UBOOL HasDefaultProfile();                                                      // 0x1d7260
    UBOOL CreateDefaultProfile();                                                   // 0x1d72f0
    UBOOL LoadDefaultProfile();                                                     // 0x1d73e0
    // Asks a question or tells about an error. The listener hears the answer under the number of the message.
    bool ShowMessage(INT Message, const FString &Title, const FString &Text, INT Buttons, INT DefaultButton,
                     CMessageListener *Listener, const FString &AcceptText, const FString &CancelText,
                     INT Option9, INT Option10, INT Option11);                      // 0x1da6d0

    USCMagmaInteraction *Interaction;
    bool bInitialized;
    INT Player;
    INT unk_10;
    bool bKeyHandled;
    bool unk_15;
    INT unk_18;
    BYTE unk_1c[0xc8 - 0x1c];
    CMoviePlayer *Movies;                           // 0xc8, a counted reference
    magma::WidgetHandlerReference SoundHandler;     // 0xcc
    BYTE unk_d0[0x12c - 0xd0];
    CPlayerProfile *Profile;                        // 0x12c
    FString ProfileName;                            // 0x130
    BYTE unk_13c[0x148 - 0x13c];
};

// The menus of a running game. Vtable at VA 0x110df088.
class CGameMenuManager : public CMenuManager {
public:
    void CloseSaveGamePage(INT Option);                                             // 0x221e60
};

// The menus before a game. Vtable at VA 0x110df7a0.
class CPreGameMenuManager : public CMenuManager {
public:
    void ShowProfiles(bool bShow);                                                  // 0x226c20
    bool IsHostRequested();                                                         // 0x226c50
    bool IsConnectRequested(TCHAR *Address);                                        // 0x226c80
    void StartMusic();                                                              // 0x227200
};

#endif // CAMPAIGN_MENUS_MENU_MANAGER_H
