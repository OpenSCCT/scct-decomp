// picture_button.cpp -- a window with a picture for each of its two states and the tool tip that names it
//
// The names of the functions are invented. Those of the classes are the names of their window classes.
#include "window.h"
#include "window_resources.h"
#include "../core/app_text.h"

#define TTM_ADDTOOLW 0x0432
#define TTF_SUBCLASS 0x0010
#define TTS_ALWAYSTIP 1
#define TOOL_TIP 900        // the identifier of the tool tip window

struct TOOLINFO {
    UINT cbSize;
    UINT uFlags;
    HWND hwnd;
    UINT uId;
    RECT rect;
    HINSTANCE hinst;
    TCHAR *lpszText;
    LPARAM lParam;
};

// WToolTip::AddTool: gives an area of a window its text. Without an area the whole window has it.
void WToolTip::AddTool(HWND Window, FString Text, INT Id, FRect *Area)
{
    RECT Client;
    ::GetClientRect(Window, &Client);
    TCHAR Buffer[128] = L"";
    appStrcpy(Buffer, *Text);
    TOOLINFO Tool;
    Tool.cbSize = sizeof(TOOLINFO);
    Tool.uFlags = TTF_SUBCLASS;
    Tool.hwnd = Window;
    Tool.hinst = hInstance;
    Tool.uId = ControlId + Id;
    Tool.lpszText = Buffer;
    if (Area) {
        Tool.rect.left = Area->Min.X;
        Tool.rect.top = Area->Min.Y;
        Tool.rect.right = Area->Max.X;
        Tool.rect.bottom = Area->Max.Y;
    } else {
        Tool.rect.left = Client.left;
        Tool.rect.top = Client.top;
        Tool.rect.right = Client.right;
        Tool.rect.bottom = Client.bottom;
    }
    SendMessageX(*this, TTM_ADDTOOLW, 0, (LPARAM)&Tool);
}

// WPictureButton::OnSize: gives the new area its tool tip.
void WPictureButton::OnSize(DWORD Flags, INT Width, INT Height)
{
    RECT Client;
    ::GetClientRect(hWnd, &Client);
    if (ToolTip && Text.Len())
        ToolTip->AddTool(hWnd, Text, 0);
}

// WPictureButton::SetUp
void WPictureButton::SetUp(FString InText, INT InCommand, INT X, INT Y, INT Width, INT Height,
    HBITMAP InNormalPicture, INT NormalX, INT NormalY, INT NormalWidth, INT NormalHeight, HBITMAP InDownPicture,
    INT DownX, INT DownY, INT DownWidth, INT DownHeight)
{
    bSetUp = 1;
    Text = InText;
    Command = InCommand;
    Place.Min.X = X;
    Place.Min.Y = Y;
    Place.Max.X = Width;
    Place.Max.Y = Height;
    NormalPicture = InNormalPicture;
    NormalPart.Min.X = NormalX;
    NormalPart.Min.Y = NormalY;
    NormalPart.Max.X = NormalWidth;
    NormalPart.Max.Y = NormalHeight;
    DownPicture = InDownPicture;
    DownPart.Min.X = DownX;
    DownPart.Min.Y = DownY;
    DownPart.Max.X = DownWidth;
    DownPart.Max.Y = DownHeight;
}

// WToolTip::GetWindowClassName
void WToolTip::GetWindowClassName(TCHAR *Result)
{
    MAKE_WINDOW_CLASS_NAME(Result, L"WToolTip");
}

// WToolTip::OpenWindow
void WToolTip::OpenWindow()
{
    PerformCreateWindowEx(0, 0, TTS_ALWAYSTIP, 0, 0, 0, 0, 0, 0, hInstance);
    SendMessageX(*this, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
}

// WPictureButton::OpenWindow
void WPictureButton::OpenWindow()
{
    MdiChild = 0;
    PerformCreateWindowEx(0, 0, WS_CHILD | WS_VISIBLE | WS_CLIPSIBLINGS | WS_CLIPCHILDREN, Place.Min.X, Place.Min.Y,
        Place.Max.X, Place.Max.Y, OwnerWindow ? OwnerWindow->hWnd : 0, 0, hInstance);
    SendMessageX(hWnd, WM_SETFONT, (WPARAM)GetStockObject(DEFAULT_GUI_FONT), 0);
    ToolTip = new(L"new") WToolTip(this, TOOL_TIP);
    ToolTip->OpenWindow();
}
