// frame_rate_display.cpp -- the frame rate and the version of the program in a corner of the screen
#include "engine.h"
#include "viewport.h"
#include "../canvas/ucanvas.h"
#include "../core/app_cycles.h"
#include "../core/app_strings.h"
#include "../core/machine_info.h"
// The next two show bodies of FString functions. The compiler then knows that they keep no pointer.
#include "../core/fstring_inline.h"
#include "../render/canvas_batches.h"

// The counts of four kinds at three places. The names are invented.
struct FHitCounts {
    INT First[4];
    INT Second[4];
    INT Third[4];
};

// SumFirst -- all of the first four counts. The name is invented.
INT SumFirst(const FHitCounts *Counts)
{
    INT Sum = 0;
    for (INT i = 0; i < 4; i++) {
        Sum += Counts->First[i];
    }
    return Sum;
}

// SumSecond -- all of the second four counts. The name is invented.
INT SumSecond(const FHitCounts *Counts)
{
    INT Sum = 0;
    for (INT i = 0; i < 4; i++) {
        Sum += Counts->Second[i];
    }
    return Sum;
}

// SumThird -- all of the third four counts. The name is invented.
INT SumThird(const FHitCounts *Counts)
{
    INT Sum = 0;
    for (INT i = 0; i < 4; i++) {
        Sum += Counts->Third[i];
    }
    return Sum;
}

// GetRatio -- the first counts for one of the second, or 0 without these. The name is invented.
FLOAT GetRatio(const FHitCounts *Counts)
{
    INT Second = SumSecond(Counts);
    if (Second) {
        return (FLOAT)SumFirst(Counts) / Second;
    }
    return 0.f;
}

// GetCost -- the first counts, where one of the first kind is as much as ten others. The name is
// invented.
INT GetCost(const FHitCounts *Counts)
{
    return SumFirst(Counts) + Counts->First[0] * 9;
}

// VIEW: part of the class of frame_counter.cpp. Engine::Stats points to one. The names are
// invented.
class FFrameRateDisplay {
public:
    void SetOwner(INT NewOwner);
    FString Draw(UViewport *Viewport, UEngine *Engine);

    INT   unk_0;
    INT   unk_4;
    INT   Owner;                // 0x08
    DWORD LastCycles;           // 0x0c, the clock at the last frame
    INT   UseCount;             // 0x10
};

// FFrameRateDisplay::SetOwner -- counts how often the same owner comes. The names are invented.
void FFrameRateDisplay::SetOwner(INT NewOwner)
{
    if (Owner != NewOwner) {
        unk_0 = 0;
        UseCount = 1;
        Owner = NewOwner;
    }
    if (Owner) {
        UseCount++;
    }
}

// The names are invented.
extern INT GVersionFrames;              // 0x11223768
extern INT GHighestRate;                // 0x1122376c
extern INT GAverageRate;                // 0x11223770
extern FLOAT GMeasuredSeconds;          // 0x11223774
extern INT GMeasuredFrames;             // 0x11223778
extern INT GLowestRate;                 // 0x111c2218

// FFrameRateDisplay::Draw -- writes the frame rate of this frame, the average of the last ten and
// the lowest and highest since then, and for 500 frames the version. Gives back the text of the rate.
// The strings show what it does, the names are invented.
FString FFrameRateDisplay::Draw(UViewport *Viewport, UEngine *Engine)
{
    UCanvas *Canvas = Viewport->Canvas;
    FString Result;
    FString Rate;
    FString Average;

    DWORD Cycles = appCycles();
    DWORD Elapsed = Cycles - LastCycles;
    LastCycles = Cycles;

    DWORD OldSizeX = Viewport->SizeX;
    DWORD SizeX = OldSizeX;
    DWORD OldSizeY = Viewport->SizeY;
    DWORD SizeY = OldSizeY;
    INT OldOrgX = (INT)Canvas->OrgX;
    INT OldOrgY = (INT)Canvas->OrgY;
    INT OldClipX = (INT)Canvas->ClipX;
    INT OldClipY = (INT)Canvas->ClipY;
    INT Old94 = Viewport->unk_94;
    INT Old98 = Viewport->unk_98;
    if (Engine->bMultiplayer && !Engine->bOnline) {
        SizeX = 640;
        SizeY = 480;
        Canvas->SetRegion(0, 0, 640, 480);
        Viewport->unk_94 = 0;
        Viewport->unk_98 = 0;
        Viewport->SizeX = 640;
        Viewport->SizeY = 480;
    }
    FLOAT ScaleX = 640.f / SizeX;
    FLOAT ScaleY = 480.f / SizeY;

    GMeasuredFrames++;
    DOUBLE Seconds = Elapsed * GSecondsPerCycle;
    GMeasuredSeconds += Seconds;
    if (GMeasuredFrames == 10) {
        GAverageRate = (INT)(10.f / GMeasuredSeconds);
        GMeasuredFrames = 0;
        GMeasuredSeconds = 0.f;
        GLowestRate = 0x7fffffff;
        GHighestRate = 0;
    }

    if (Engine->bShowFrameRate) {
        INT FrameRate = (INT)(1.0 / Seconds);
        INT XL = 0;
        INT YL = 0;
        if (GLowestRate > FrameRate) {
            GLowestRate = FrameRate;
        }
        if (GHighestRate < FrameRate) {
            GHighestRate = FrameRate;
        }
        if (FrameRate < 25) {
            Canvas->DrawColor = FColor(255, 0, 0, 255);
        } else if (FrameRate < 30) {
            Canvas->DrawColor = FColor(255, 255, 0, 255);
        } else {
            Canvas->DrawColor = FColor(0, 255, 0, 255);
        }
        Canvas->CurX = 0.f;
        Canvas->CurY = 0.f;
        Rate = FString::Printf(L"%u FPS", FrameRate);
        Result += *Rate;
        Canvas->WrappedStrLenf(Canvas->SmallFont, XL, YL, *Rate);
        Canvas->CurX = (INT)((SizeX - 16) * ScaleX) - XL;
        Canvas->CurY = (INT)(ScaleY * 96.f);
        Canvas->WrappedPrintf(Canvas->SmallFont, 0, *Rate);

        Average = FString::Printf(L"%u FPS", GAverageRate);
        Canvas->WrappedStrLenf(Canvas->SmallFont, XL, YL, *Average);
        Canvas->CurX = (INT)((SizeX - 16) * ScaleX) - XL;
        Canvas->CurY = (INT)(ScaleY * 115.f);
        Canvas->WrappedPrintf(Canvas->SmallFont, 0, *Average);

        FString Range = FString::Printf(L"[%u - %u]", GLowestRate, GHighestRate);
        Canvas->WrappedStrLenf(Canvas->SmallFont, XL, YL, *Range);
        Canvas->CurX = (INT)((SizeX - 16) * ScaleX) - XL;
        Canvas->CurY = (INT)(ScaleY * 134.f);
        Canvas->WrappedPrintf(Canvas->SmallFont, 0, *Range);
    }

    if (Engine->bShowVersionString) {
        if (GVersionFrames++ < 500) {
            TCHAR Text[1024];
            Canvas->DrawColor = FColor(255, 255, 255, 255);
            appSprintf(Text, L"Current Build: %s", L"1.05.157");
            Canvas->CurX = 0.f;
            Canvas->CurY = 0.f;
            Canvas->WrappedPrintf(Canvas->ETextFont, 0, Text);
        } else {
            GVersionFrames = 0;
            Engine->bShowVersionString = 0;
        }
    }
    Canvas->CanvasUtil->Flush(1);

    if (Engine->bMultiplayer && !Engine->bOnline) {
        Canvas->SetRegion(OldOrgX, OldOrgY, OldClipX, OldClipY);
        Viewport->unk_94 = Old94;
        Viewport->unk_98 = Old98;
        Viewport->SizeX = OldSizeX;
        Viewport->SizeY = OldSizeY;
    }
    return Result;
}
