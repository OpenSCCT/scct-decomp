// direct_play_user.cpp -- the engine's side of the DirectPlay session: voices make noise in the game
//
// The names of the classes, members and functions are invented.
#include "direct_play_user.h"
#include "coop_messages.h"
#include "../actor/controllers.h"
#include "../actor/pawns.h"
#include "../engine/client.h"
#include "../engine/engine.h"
#include "../engine/viewport.h"
#include <wchar.h>

extern "C" __declspec(dllimport) HRESULT __stdcall CoInitialize(void *Reserved);

extern const GUID GDirectPlayApplication;               // 0x110db87c, the program in a DirectPlay session

extern UBOOL GVoiceMakesNoise;                          // 0x1122377c
extern DWORD GQuietestVoice;                            // 0x11223780
extern DWORD GVoiceNoiseDelay;                          // 0x11223784
extern INT GUnk_11223788;
extern FLOAT GVoiceNoiseScale;                          // 0x1122378c
extern INT GUnk_11223790;
extern CDirectPlayUser *GDirectPlayUser;                // 0x11223794
extern TCHAR GDirectPlayErrorText[];                    // 0x11223798

// What a game tells the other one of a voice that the enemies can hear.
struct FVoiceNoise {
    INT     unk_0;
    FLOAT   Loudness;
    INT     unk_8;
    FVector Location;
};

template class TObserverList<CDirectPlayUser *>::TIterator;

// CDirectPlayUser::Tick -- lets the session work for this frame
void CDirectPlayUser::Tick()
{
    if (NoiseDelay > 0) {
        NoiseDelay--;
    }
    INT Dropped;
    GetDirectPlayPeer()->Update(&Dropped);
}

// GetDirectPlayErrorText -- a text for an error number of DirectPlay
const TCHAR *GetDirectPlayErrorText(HRESULT Error)
{
    swprintf(GDirectPlayErrorText, L"DirectPLay/Voice Error :0x%08X", Error);
    return GDirectPlayErrorText;
}

// CDirectPlayUser::Host -- opens a session for the other player and its voice chat
HRESULT CDirectPlayUser::Host(const TCHAR *Name, INT Option, const GUID &Compression)
{
    HRESULT Result = GetDirectPlayPeer()->Init(GDirectPlayApplication, 9102);
    if (FAILED(Result)) {
        return Result;
    }
    Result = GetDirectPlayPeer()->Host(Name, 2, 0, 0, 0);
    if (FAILED(Result)) {
        return Result;
    }
    Result = GetDirectPlayPeer()->HostVoice(Engine->Client->Viewports(0)->GetWindow(), 0, Player, Compression, 0);
    return FAILED(Result) ? Result : 0;
}

// CDirectPlayUser::Connected -- joins the voice chat of the session
void CDirectPlayUser::Connected(INT, INT)
{
    GetDirectPlayPeer()->ConnectVoice(Engine->Client->Viewports(0)->GetWindow(), 0, Player, 0);
}

// CDirectPlayUser::VoiceConnected -- starts to talk
void CDirectPlayUser::VoiceConnected()
{
    GetDirectPlayPeer()->IsHost();
    if (SUCCEEDED(GetDirectPlayPeer()->StartVoice(0, 0))) {
        Controller = Engine->Client->Viewports(0)->InputSelector->GetFirstController();
        bVoice = true;
    }
}

// CDirectPlayUser::TestVoice -- tests the microphone and the speakers of this computer
HRESULT CDirectPlayUser::TestVoice(UBOOL bAsk)
{
    return GetDirectPlayPeer()->TestVoice(Engine->Client->Viewports(0)->GetWindow(), bAsk);
}

// CDirectPlayUser::Speaking -- a loud voice makes a noise where the character of the player stands
void CDirectPlayUser::Speaking(DWORD Level, INT)
{
    if (NoiseDelay == 0) {
        if (GVoiceMakesNoise) {
            if (Level >= GQuietestVoice) {
                APawn *Pawn = Engine->Client->Viewports(0)->InputSelector->GetFirstController()->Pawn;
                if (Pawn && Pawn->Health > 0) {
                    FVoiceNoise Noise;
                    Noise.Loudness = Level * GVoiceNoiseScale;
                    Noise.unk_8 = 0;
                    Noise.Location.X = Pawn->Location.X;
                    Noise.Location.Y = Pawn->Location.Y;
                    Noise.Location.Z = Pawn->Location.Z;
                    SendCoopMessage(1, &Noise);
                }
            }
        }
        NoiseDelay = GVoiceNoiseDelay;
    }
}

// CDirectPlayUser::CDirectPlayUser -- a user without a session
CDirectPlayUser::CDirectPlayUser()
{
    bVoice = false;
    Player = -1;
    NoiseDelay = 0;
    unk_14 = 0;
    Engine = 0;
    Controller = 0;
    CoInitialize(0);
}

// CDirectPlayPeer::AddUser -- a user hears of what happens in the session
void CDirectPlayPeer::AddUser(CDirectPlayUser *User)
{
    CDirectPlayUserList::TIterator Place = CDirectPlayUserList::TIterator(Users.Find(User));
    if (!Place.IsValid()) {
        Users.Add(User);
    }
}

// CDirectPlayPeer::RemoveUser -- takes a user out of both lists
void CDirectPlayPeer::RemoveUser(CDirectPlayUser *User)
{
    CDirectPlayUserList::TIterator UserPlace = Users.Find(User);
    if (UserPlace.IsValid()) {
        Users.Remove(UserPlace);
    }
    CDirectPlayUserList::TIterator ListenerPlace = Listeners.Find(User);
    if (ListenerPlace.IsValid()) {
        Listeners.Remove(ListenerPlace);
    }
}

// CreateDirectPlayUser -- makes the peer and the one user of it
CDirectPlayUser *CreateDirectPlayUser()
{
    GDirectPlayUser = new CDirectPlayUser;
    CreateDirectPlayPeer()->AddUser(GDirectPlayUser);
    GVoiceMakesNoise = 0;
    GQuietestVoice = 30;
    GVoiceNoiseDelay = 2;
    GUnk_11223788 = 5;
    GVoiceNoiseScale = 1.f;
    GUnk_11223790 = 1000;
    return GDirectPlayUser;
}

// DestroyDirectPlayUser -- closes the session and frees the peer and its user
void DestroyDirectPlayUser()
{
    if (GDirectPlayUser) {
        GetDirectPlayPeer()->RemoveUser(GDirectPlayUser);
        GDirectPlayUser->Close();
        DestroyDirectPlayPeer();
        delete GDirectPlayUser;
        GDirectPlayUser = 0;
    }
}

// CDirectPlayUser::Join -- joins the session at the address in a URL
HRESULT CDirectPlayUser::Join(const TCHAR *Url, INT InPlayer)
{
    Player = InPlayer;
    CoInitialize(0);
    HRESULT Result = GetDirectPlayPeer()->Init(GDirectPlayApplication, 9102);
    if (FAILED(Result)) {
        return Result;
    }
    FString Text(Url);
    INT Start = Text.InStr(L"/address=") + 9;
    FString Address = Text.Mid(Start, Text.InStr(L";port") - Start);
    Result = GetDirectPlayPeer()->Connect(*Address, 0, 0);
    if (FAILED(Result)) {
        return Result;
    }
    return 0;
}
