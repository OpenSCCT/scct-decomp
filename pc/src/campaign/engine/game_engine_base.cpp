// game_engine_base.cpp -- UGameEngine, its short answers to the viewports and the network
#include "client.h"
#include "engine.h"
#include "viewport.h"

// UGameEngine::ChallengeResponse
//
// Turns the number of a server into the answer that proves the same program at the other end.
INT UGameEngine::ChallengeResponse(INT Challenge)
{
    return (Challenge * 237) ^ (Challenge >> 16) ^ (Challenge << 16) ^ 0x93fe92ce;
}

// UGameEngine::SetProgress
void UGameEngine::SetProgress(const TCHAR *Text1, const TCHAR *Text2, FLOAT Seconds)
{
}

// UGameEngine::CancelPending
void UGameEngine::CancelPending()
{
}

// UGameEngine::GetMaxTickRate
FLOAT UGameEngine::GetMaxTickRate()
{
    return 0.0f;
}

// UGameEngine::VirtualSlot55
void UGameEngine::VirtualSlot55()
{
}

// UGameEngine::StopRenderWorld
//
// Stops or resumes the drawing of the world and asks for one more update of the picture.
void UGameEngine::StopRenderWorld(UBOOL bStop)
{
    m_bStopRenderWorld = bStop;
    m_bRenderUpdateRequested = 1;
}

// UGameEngine::VirtualSlot35
void UGameEngine::VirtualSlot35(INT Option1, INT Option2, INT Option3)
{
}

// UGameEngine::MousePosition
void UGameEngine::MousePosition(UViewport *Viewport, DWORD Buttons, FLOAT X, FLOAT Y)
{
    if (Viewport) {
        Viewport->WindowsMouseX = X;
        Viewport->WindowsMouseY = Y;
    }
}

// UGameEngine::VirtualSlot36
void UGameEngine::VirtualSlot36(INT Option1, INT Option2, INT Option3, INT Option4)
{
}

// UGameEngine::VirtualSlot37
void UGameEngine::VirtualSlot37(INT Option1, INT Option2, INT Option3, INT Option4)
{
}

// UGameEngine::SetClientTravel
//
// Keeps where a player goes next. Tick reads it.
void UGameEngine::SetClientTravel(UPlayer *Player, const TCHAR *NextURL, UBOOL bItems, INT TravelType,
                                  const TCHAR *Option5)
{
    UViewport *Viewport = Cast<UViewport>(Player);
    Viewport->TravelURL = NextURL;
    Viewport->unk_168 = Option5;
    Viewport->TravelType = TravelType;
    Viewport->bTravelItems = bItems;
}
