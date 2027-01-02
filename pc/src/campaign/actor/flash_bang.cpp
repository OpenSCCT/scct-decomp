// flash_bang.cpp -- how a flash grenade blinds the player
//
// The names of the functions are invented. Those of the members are the scripts'.
#include "../core/app_cycles.h"
#include "../core/machine_info.h"
#include "../math/app_math.h"
#include "../d3d/d3d_render_interface.h"
#include "player_controller_views.h"

// APlayerController::StartFlashBang: starts to blind the player. The name is invented.
void APlayerController::StartFlashBang(FLOAT Duration, FLOAT WhitenessScale)
{
    _flashBangElapsed = 0.0f;
    _flashBangDuration = Duration;
    _flashBangWhitenessScale = WhitenessScale;
    _flashBangPauseOccured = 0;
    _flashBangBGFactor = 0.0f;
    _flashBagnWhiteFactor = 1.0f;
    _flashBangLastCycle = appCycles();
}

// APlayerController::DrawFlashBang: makes the picture white and lets it come back. While the game is paused the last
// picture stays. The name is invented.
void APlayerControllerView::DrawFlashBang(INT Option1, FD3DRenderInterface *RI, UBOOL bCalculateOnly)
{
    DWORD Cycles = appCycles();
    bool bFirst = true;
    if (_flashBangElapsed >= 0.0f && _flashBangElapsed < _flashBangDuration) {
        if (_flashBangPauseOccured) {
            _flashBangPauseOccured = 0;
            bFirst = false;
            _flashBangLastCycle = Cycles;
        }
        FLOAT Done = _flashBangElapsed / _flashBangDuration;
        FLOAT Left = 1.0f - Done;
        FLOAT Background = appPow(Left, 0.25);
        FLOAT White = appPow(1.0f - Done, 8.0) * _flashBangWhitenessScale;
        FLOAT Keep = 1.0f - White;
        FLOAT LastBackground = Keep * _flashBangBGFactor * Background + (1.0f - Background);
        _flashBangBGFactor = LastBackground;
        FLOAT LastWhite = (Keep * _flashBagnWhiteFactor + White) * Background;
        _flashBagnWhiteFactor = LastWhite;
        if (!bCalculateOnly) {
            if (bFirst)
                RI->VirtualSlot94(1, *(INT *)&Background, *(INT *)&White);
            else
                RI->VirtualSlot94(0, *(INT *)&LastBackground, *(INT *)&LastWhite);
        }
        _flashBangElapsed += (Cycles - _flashBangLastCycle) * GSecondsPerCycle;
    }
    _flashBangLastCycle = Cycles;
}
