// versus_windows_viewport_exec.cpp -- the console commands of the Windows viewport
#include "versus_windows_viewport_exec.h"

// Text and range helpers; their names are invented.
inline INT appAtoi(const TCHAR *Text) { return _wtoi(Text); }
inline const TCHAR *appStrchr(const TCHAR *Text, INT Find) { return wcschr(Text, Find); }

template <class T> inline T Clamp(const T Value, const T Low, const T High)
{
    return Value < Low ? Low : Value > High ? High : Value;
}
#define MAX_OF(A, B) ((A) > (B) ? (A) : (B))
#define MIN_OF(A, B) ((A) < (B) ? (A) : (B))

// UWindowsViewport::Exec: runs a console command about the window, the display mode or the render
// device. While GChatCommandsOnly is set, only the chat and server commands are let through.
UBOOL UWindowsViewport::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (GChatCommandsOnly && !UnkFunc_10b0f530(this, Cmd))
        return 0;
    if (UViewport::Exec(Cmd, Ar)) {
        return 1;
    } else if (ParseCommand(&Cmd, L"ENDFULLSCREEN")) {
        if (BlitFlags & 1)
            SetDisplaySize();
        return 1;
    } else if (ParseCommand(&Cmd, L"TOGGLEFULLSCREEN")) {
        ToggleFullscreen();
        return 1;
    } else if (ParseCommand(&Cmd, L"GETCURRENTRES")) {
        Ar.Logf(L"%ix%i", SizeX, SizeY);
        return 1;
    } else if (ParseCommand(&Cmd, L"GETCURRENTCOLORDEPTH")) {
        Ar.Logf(L"%i", (ColorBytes ? ColorBytes : 2) * 8);
        return 1;
    } else if (ParseCommand(&Cmd, L"GETCOLORDEPTHS")) {
        Ar.Log("32");
        return 1;
    } else if (ParseCommand(&Cmd, L"GETCURRENTRENDERDEVICE")) {
        Ar.Log(RenDev->GetClass()->GetPathName());
        return 1;
    } else if (ParseCommand(&Cmd, L"GRAPHICQUALITY")) {
        RenDev->SetGraphicQuality(this, Clamp(appAtoi(Cmd), 0, 2));
    } else if (ParseCommand(&Cmd, L"GRAPHICPOSTQUALITY")) {
        RenDev->SetGraphicPostQuality(this, MIN_OF(MAX_OF(appAtoi(Cmd), 0), 1));
    } else if (ParseCommand(&Cmd, L"SETRES")) {
        INT X = appAtoi(Cmd);
        const TCHAR *Text = appStrchr(Cmd, 'x') ? appStrchr(Cmd, 'x') + 1
            : appStrchr(Cmd, 'X') ? appStrchr(Cmd, 'X') + 1 : NoHeightText;
        INT Y = appAtoi(Text);
        Text = appStrchr(Text, 'x') ? appStrchr(Text, 'x') + 1
            : appStrchr(Text, 'X') ? appStrchr(Text, 'X') + 1 : NoColorDepthText;
        INT BitDepth = appAtoi(Text);
        UBOOL bFullscreen = VirtualSlot38() || bFullscreenOnly;
        if (appStrchr(Text, 'w') || appStrchr(Text, 'W'))
            bFullscreen = 0;
        else if (appStrchr(Text, 'f') || appStrchr(Text, 'F'))
            bFullscreen = 1;
        if (X && Y) {
            INT NewColorBytes = 0;
            switch (BitDepth) {
            case 16:
                NewColorBytes = 2;
                break;
            case 24:
            case 32:
                NewColorBytes = 4;
                break;
            }
            HoldCount++;
            UBOOL bChanged = RenDev->SetRes(this, X, Y, bFullscreen || bFullscreenOnly,
                NewColorBytes, 1);
            HoldCount--;
            if (!bChanged)
                SetDisplaySize();
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"TEMPSETRES")) {
        INT X = appAtoi(Cmd);
        const TCHAR *Text = appStrchr(Cmd, 'x') ? appStrchr(Cmd, 'x') + 1
            : appStrchr(Cmd, 'X') ? appStrchr(Cmd, 'X') + 1 : NoTemporaryHeightText;
        INT Y = appAtoi(Text);
        Text = appStrchr(Text, 'x') ? appStrchr(Text, 'x') + 1
            : appStrchr(Text, 'X') ? appStrchr(Text, 'X') + 1 : NoTemporaryColorDepthText;
        INT BitDepth = appAtoi(Text);
        UBOOL bFullscreen = VirtualSlot38() || bFullscreenOnly;
        if (appStrchr(Text, 'w') || appStrchr(Text, 'W'))
            bFullscreen = 0;
        else if (appStrchr(Text, 'f') || appStrchr(Text, 'F'))
            bFullscreen = 1;
        UClient *Client = GetOuterUClient();
        INT SavedX, SavedY;
        if (bFullscreen) {
            SavedX = Client->FullscreenViewportX;
            SavedY = Client->FullscreenViewportY;
        } else {
            SavedX = Client->WindowedViewportX;
            SavedY = Client->WindowedViewportY;
        }
        if (X && Y) {
            INT NewColorBytes = 0;
            switch (BitDepth) {
            case 16:
                NewColorBytes = 2;
                break;
            case 24:
            case 32:
                NewColorBytes = 4;
                break;
            }
            HoldCount++;
            UBOOL bChanged = RenDev->SetRes(this, X, Y, bFullscreen || bFullscreenOnly,
                NewColorBytes, 0);
            HoldCount--;
            if (!bChanged)
                SetDisplaySize();
        }
        if (bFullscreen) {
            Client->FullscreenViewportX = SavedX;
            Client->FullscreenViewportY = SavedY;
        } else {
            Client->WindowedViewportX = SavedX;
            Client->WindowedViewportY = SavedY;
        }
        Client->SaveConfig();
        return 1;
    } else if (ParseCommand(&Cmd, L"GETMAXRES")) {
        Ar.Logf(L"%i", RenDev->GetMaxResolution(this));
        return 1;
    } else if (ParseCommand(&Cmd, L"GETMAXQUAL")) {
        Ar.Logf(L"%i", RenDev->GetMaxQuality(this));
        return 1;
    }
    return 0;
}
