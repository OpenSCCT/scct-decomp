// config_wizard.cpp -- the wizard of the launcher and its pages
#include "config_wizard.h"
#include "../core/fstring_inline.h"
#include "program_paths.h"
#include "../core/compiled_out_check.h"
#include "../core/array_iterator.h"
#include "../core/app_text.h"
#include "../core/config_cache.h"
#include "../core/file_manager.h"
#include "../core/machine_info.h"
#include "../object/class.h"
#include "../render/render_device.h"

extern "C" __declspec(dllimport) void __stdcall Sleep(DWORD Milliseconds);

#define WM_SETICON 0x0080
#define ICON_BIG 1
#define STM_SETIMAGE 0x0172
#define IMAGE_BITMAP 0
#define BM_GETCHECK 0x00f0
#define BM_SETCHECK 0x00f1
#define BST_CHECKED 1
#define SW_SHOWNORMAL 1
#define LINE_END L"\r\n"

// The resources of the module: dialogs, then the controls of each. The names are invented.
#define DIALOG_SAFE_MODE 2020
#define DIALOG_SAFE_OPTIONS 2021
#define DIALOG_DETAIL 2018
#define DIALOG_RENDERER 2017
#define DIALOG_DRIVER 2022

#define LABEL_LOGO 1024

#define BUTTON_NO_SOUND 1108
#define BUTTON_NO_3D_SOUND 1109
#define BUTTON_NO_3D_VIDEO 1110
#define BUTTON_DEFAULT_RES 1111
#define BUTTON_NO_DIRECT_DRAW 1112
#define BUTTON_RESET_CONFIG 1113
#define BUTTON_NO_PROCESSOR 1114
#define BUTTON_NO_JOY 1115

#define LIST_RENDERERS 1103
#define LABEL_DESCRIPTION 1104
#define BUTTON_SHOW_COMPATIBLE 1109
#define BUTTON_SHOW_ALL 1110

#define EDIT_DETAIL 1100

#define LABEL_CARD 1111
#define BUTTON_DRIVER_PAGE 1113

#define BUTTON_RUN 1108
#define BUTTON_SAFE_OPTIONS 1109
#define BUTTON_VIDEO 1110
#define BUTTON_WEB 1058

// A program or a page that Windows opens.
#define ShellExecuteX(Window, Verb, File, Parameters, Directory, Show) \
    WINDOW_CALL(ShellExecuteW(Window, Verb, File, Parameters, Directory, Show), \
        ShellExecuteA(Window, TCHAR_TO_ANSI(Verb), TCHAR_TO_ANSI(File), TCHAR_TO_ANSI(Parameters), \
            TCHAR_TO_ANSI(Directory), Show))

// Whether a button of a page is checked. These two and their names are invented.
inline UBOOL IsButtonChecked(const WButton &Button)
{
    return SendMessageX(Button, BM_GETCHECK, 0, 0) == BST_CHECKED;
}

inline void CheckButton(const WButton &Button, UBOOL bChecked)
{
    SendMessageX(Button, BM_SETCHECK, bChecked, 0);
}

// WConfigPageRenderer::GetCurrentDriver: the class of the chosen renderer, or an empty text.
FString WConfigPageRenderer::GetCurrentDriver()
{
    check(this);
    if (RendererList.GetCurrent() >= 0) {
        FString Name = RendererList.GetString(RendererList.GetCurrent());
        for (TArrayIterator<FRegistryObjectInfo> It(Classes); It; ++It) {
            FString Path = It->Object, Left, Right, Temp;
            if (Path.Split(L".", &Left, &Right)) {
                if (Name == Localize(*Right, L"ClassCaption", *Left, 0, 0, 1))
                    return Path;
            }
        }
    }
    return L"";
}

WINDOW_FUNCTIONS(WConfigWizard)

// WConfigWizard::WConfigWizard
WConfigWizard::WConfigWizard() : LogoStatic(this, LABEL_LOGO), unk_330(0)
{
    InitProgramPaths();
}

// WConfigWizard::OnInitDialog
void WConfigWizard::OnInitDialog()
{
    WWizardDialog::OnInitDialog();
    SendMessageX(hWnd, WM_SETICON, ICON_BIG, (LPARAM)LoadIconX(hInstance, MAKEINTRESOURCE(ICON_GAME)));
    LogoBitmap.LoadFile(L"..\\Help\\Logo.bmp");
    SendMessageX(LogoStatic, STM_SETIMAGE, IMAGE_BITMAP, (LPARAM)LogoBitmap.GetBitmapHandle());
    SetText(*Title);
    SetForegroundWindow(hWnd);
}

// WConfigPageSafeOptions::WConfigPageSafeOptions
WConfigPageSafeOptions::WConfigPageSafeOptions(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageSafeOptions", DIALOG_SAFE_OPTIONS, InWizard), Wizard(InWizard),
      NoSoundButton(this, BUTTON_NO_SOUND), No3DSoundButton(this, BUTTON_NO_3D_SOUND),
      No3DVideoButton(this, BUTTON_NO_3D_VIDEO), NoDirectDrawButton(this, BUTTON_NO_DIRECT_DRAW),
      DefaultResButton(this, BUTTON_DEFAULT_RES), ResetConfigButton(this, BUTTON_RESET_CONFIG),
      NoProcessorButton(this, BUTTON_NO_PROCESSOR), NoJoyButton(this, BUTTON_NO_JOY)
{
}

// WConfigPageSafeOptions::GetNextText
const TCHAR *WConfigPageSafeOptions::GetNextText()
{
    return LocalizeGeneral(L"Run", L"Startup", 0);
}

// WConfigPageSafeOptions::GetNext: starts the program again with the chosen options. The code asks the button for the
// 3D sound five times, where the names of the options suggest three other buttons.
WWizardPage *WConfigPageSafeOptions::GetNext()
{
    FString CmdLine;
    if (IsButtonChecked(NoSoundButton))
        CmdLine += L" -nosound";
    if (IsButtonChecked(No3DSoundButton))
        CmdLine += L" -no3dsound";
    if (IsButtonChecked(No3DSoundButton))
        CmdLine += L" -nohard";
    if (IsButtonChecked(No3DSoundButton))
        CmdLine += L" -nohard -noddraw";
    if (IsButtonChecked(No3DSoundButton))
        CmdLine += L" -defaultres";
    if (IsButtonChecked(NoProcessorButton))
        CmdLine += L" -nommx -nokni -nok6";
    if (IsButtonChecked(NoJoyButton))
        CmdLine += L" -nojoy";
    if (IsButtonChecked(ResetConfigButton))
        GFileManager->Delete(*(FString(appPackage()) + L".ini"), 0, 0);
    ShellExecuteX(0, L"open", GProgramFile, *CmdLine, appBaseDir(), SW_SHOWNORMAL);
    Wizard->CloseDialog(0);
    return 0;
}

// WConfigPageSafeOptions::OnInitDialog: every option except the new configuration starts checked.
void WConfigPageSafeOptions::OnInitDialog()
{
    WDialog::OnInitDialog();
    CheckButton(NoSoundButton, 1);
    CheckButton(No3DSoundButton, 1);
    CheckButton(No3DVideoButton, 1);
    CheckButton(NoDirectDrawButton, 1);
    CheckButton(DefaultResButton, 1);
    CheckButton(ResetConfigButton, 0);
    CheckButton(NoProcessorButton, 1);
    CheckButton(NoJoyButton, 1);
}

WINDOW_FUNCTIONS(WConfigPageSafeOptions)

// WConfigPageRenderer::ShowDescription
void WConfigPageRenderer::ShowDescription()
{
    DescriptionLabel.SetText(Localize(L"Descriptions", *GetCurrentDriver(), L"Startup", 0, 1, 1));
}

// WConfigPageSafeMode::OnSafeOptionsButton
void WConfigPageSafeMode::OnSafeOptionsButton()
{
    Wizard->Advance(new WConfigPageSafeOptions(Wizard));
}

// WConfigPageRenderer::RefreshList: lists the renderers, all of them or those that suit the machine, and chooses the
// best one.
void WConfigPageRenderer::RefreshList()
{
    RendererList.Empty();
    UBOOL bShowAll = IsButtonChecked(ShowAllButton);
    INT BestPriority = 0;
    FString Default;
    Classes.Empty();
    UObject::GetRegistryObjects(Classes, UClass::StaticClass(), URenderDevice::StaticClass(), 0);
    for (TArrayIterator<FRegistryObjectInfo> It(Classes); It; ++It) {
        FString Path = It->Object, Left, Right, Temp;
        if (Path.Split(L".", &Left, &Right)) {
            UBOOL bShow = bShowAll;
            INT Priority = 0;
            INT DescFlags = 0;
            GConfig->GetInt(*Path, L"DescFlags", DescFlags);
            if (It->Autodetect != L""
                    && (GFileManager->FileSize(
                            *FString::Printf(L"%s\\%s", GSystemFolder, *It->Autodetect)) >= 0
                        || GFileManager->FileSize(
                            *FString::Printf(L"%s\\%s", GWindowsFolder, *It->Autodetect)) >= 0))
                bShow = Priority = 3;
            else if (DescFlags & 1)
                bShow = Priority = 2;
            else if (Path == L"SoftDrv.SoftwareRenderDevice")
                bShow = Priority = 1;
            if (bShow) {
                RendererList.AddString(*(Temp = Localize(*Right, L"ClassCaption", *Left, 0, 0, 1)));
                if (Priority >= BestPriority) {
                    Default = Temp;
                    BestPriority = Priority;
                }
            }
        }
    }
    if (Default != L"")
        RendererList.SetCurrent(RendererList.FindStringAgain(*Default), 1);
    ShowDescription();
}

// WConfigPageRenderer::WConfigPageRenderer
WConfigPageRenderer::WConfigPageRenderer(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageRenderer", DIALOG_RENDERER, InWizard), Wizard(InWizard),
      RendererList(this, LIST_RENDERERS),
      ShowCompatibleButton(this, BUTTON_SHOW_COMPATIBLE,
          FDelegate(this, (TDelegate)&WConfigPageRenderer::RefreshList)),
      ShowAllButton(this, BUTTON_SHOW_ALL, FDelegate(this, (TDelegate)&WConfigPageRenderer::RefreshList)),
      DescriptionLabel(this, LABEL_DESCRIPTION), PaintCount(0)
{
}

// WConfigPageRenderer::OnPageShown
void WConfigPageRenderer::OnPageShown()
{
}

WINDOW_FUNCTIONS(WConfigPageRenderer)

// WConfigPageRenderer::OnInitDialog
void WConfigPageRenderer::OnInitDialog()
{
    WDialog::OnInitDialog();
    CheckButton(ShowCompatibleButton, 1);
    RendererList.SelectionChangeDelegate = FDelegate(this, (TDelegate)&WConfigPageRenderer::ShowDescription);
    RendererList.DoubleClickDelegate = FDelegate(Wizard, (TDelegate)&WWizardDialog::OnNext);
    RendererList.AddString(LocalizeGeneral(L"Detecting", L"Startup", 0));
}

// WConfigPageRenderer::GetNext: keeps the choice.
WWizardPage *WConfigPageRenderer::GetNext()
{
    if (GetCurrentDriver() != L"")
        GConfig->SetString(L"Engine.Engine", L"GameRenderDevice", *GetCurrentDriver());
    if (GetCurrentDriver() == L"D3DDrv.D3DRenderDevice")
        return new WConfigPageDriver(Wizard);
    else
        return new WConfigPageDetail(Wizard);
}

// WConfigPageDetail::WConfigPageDetail
WConfigPageDetail::WConfigPageDetail(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageDetail", DIALOG_DETAIL, InWizard), Wizard(InWizard),
      DetailEdit(this, EDIT_DETAIL)
{
}

WINDOW_FUNCTIONS(WConfigPageDetail)

// WConfigPageDetail::OnInitDialog: lowers the settings that are too much for the machine and tells which.
void WConfigPageDetail::OnInitDialog()
{
    WDialog::OnInitDialog();
    FString Info;
    INT DescFlags = 0;
    FString Driver = GConfig->GetStr(L"Engine.Engine", L"GameRenderDevice");
    GConfig->GetInt(*Driver, L"DescFlags", DescFlags);

    if (Driver == L"SoftDrv.SoftwareRenderDevice" || 280.0e6 * GSecondsPerCycle > 1.0)
        GConfig->SetString(L"WinDrv.WindowsClient", L"MinDesiredFrameRate", L"20");
    else if (Driver == L"D3DDrv.D3DRenderDevice")
        GConfig->SetString(L"WinDrv.WindowsClient", L"MinDesiredFrameRate", L"28");

    if (!GIsMMX || GPhysicalMemory <= 32 * 1024 * 1024) {
        Info = Info + LocalizeGeneral(L"SoundLow", L"Startup", 0) + LINE_END;
        GConfig->SetString(L"Galaxy.GalaxyAudioSubsystem", L"UseReverb", L"False");
        GConfig->SetString(L"Galaxy.GalaxyAudioSubsystem", L"OutputRate", L"11025Hz");
        GConfig->SetString(L"Galaxy.GalaxyAudioSubsystem", L"UseSpatial", L"False");
        GConfig->SetString(L"Galaxy.GalaxyAudioSubsystem", L"UseFilter", L"False");
        GConfig->SetString(L"Galaxy.GalaxyAudioSubsystem", L"EffectsChannels", L"8");
        GConfig->SetString(L"Botpack.TournamentPlayer", L"AnnouncerVolume", L"false");
        GConfig->SetString(L"Botpack.TournamentPlayer", L"bNoVoiceTaunts", L"true");
        GConfig->SetBool(L"Galaxy.GalaxyAudioSubsystem", L"LowSoundQuality", 1);
    } else {
        Info = Info + LocalizeGeneral(L"SoundHigh", L"Startup", 0) + LINE_END;
    }

    if (GPhysicalMemory < 96 * 1024 * 1024 || (DescFlags & 8)) {
        Info = Info + LocalizeGeneral(L"SkinsLow", L"Startup", 0) + LINE_END;
        GConfig->SetString(L"WinDrv.WindowsClient", L"SkinDetail", L"Medium");
    } else {
        Info = Info + LocalizeGeneral(L"SkinsHigh", L"Startup", 0) + LINE_END;
    }

    if (GPhysicalMemory < 64 * 1024 * 1024 || (DescFlags & 4)) {
        Info = Info + LocalizeGeneral(L"WorldLow", L"Startup", 0) + LINE_END;
        GConfig->SetString(L"WinDrv.WindowsClient", L"TextureDetail", L"Medium");
    } else {
        Info = Info + LocalizeGeneral(L"WorldHigh", L"Startup", 0) + LINE_END;
    }

    if ((!GIsMMX || !GIsSSE) && Driver == L"SoftDrv.SoftwareRenderDevice") {
        Info = Info + LocalizeGeneral(L"ResLow", L"Startup", 0) + LINE_END;
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedViewportX", L"320");
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedViewportY", L"240");
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedColorBits", L"16");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenViewportX", L"320");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenViewportY", L"240");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenColorBits", L"16");
    } else if (Driver == L"SoftDrv.SoftwareRenderDevice" || (DescFlags & 4)) {
        Info = Info + LocalizeGeneral(L"ResLow", L"Startup", 0) + LINE_END;
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedViewportX", L"512");
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedViewportY", L"384");
        GConfig->SetString(L"WinDrv.WindowsClient", L"WindowedColorBits", L"16");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenViewportX", L"512");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenViewportY", L"384");
        GConfig->SetString(L"WinDrv.WindowsClient", L"FullscreenColorBits", L"16");
    } else {
        Info = Info + LocalizeGeneral(L"ResHigh", L"Startup", 0) + LINE_END;
    }
    DetailEdit.SetText(*Info);
}

// WConfigPageDetail::GetNext
WWizardPage *WConfigPageDetail::GetNext()
{
    return new WConfigPageFirstTime(Wizard);
}

// WConfigPageFirstTime::GetNextText
const TCHAR *WConfigPageFirstTime::GetNextText()
{
    return LocalizeGeneral(L"Run", L"Startup", 0);
}

WINDOW_FUNCTIONS(WConfigPageFirstTime)

// WConfigPageFirstTime::GetNext: the wizard is done.
WWizardPage *WConfigPageFirstTime::GetNext()
{
    Wizard->CloseDialog(1);
    return 0;
}

WINDOW_NAMES(WUrlButton)

// WConfigPageDriver::WConfigPageDriver
WConfigPageDriver::WConfigPageDriver(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageDriver", DIALOG_DRIVER, InWizard), Wizard(InWizard),
      WebButton(this, LocalizeGeneral(L"Direct3DWebPage", L"Startup", 0), BUTTON_DRIVER_PAGE),
      CardLabel(this, LABEL_CARD)
{
}

WINDOW_FUNCTIONS(WConfigPageDriver)

// WConfigPageDriver::OnInitDialog
void WConfigPageDriver::OnInitDialog()
{
    WDialog::OnInitDialog();
    FString CardName = GConfig->GetStr(L"D3DDrv.D3DRenderDevice", L"Description");
    if (CardName != L"")
        CardLabel.SetText(*CardName);
}

// WConfigPageDriver::GetNext
WWizardPage *WConfigPageDriver::GetNext()
{
    return new WConfigPageDetail(Wizard);
}

// WConfigPageRenderer::OnPaint: the first time, a second copy of the program finds out which graphics card there is.
void WConfigPageRenderer::OnPaint()
{
    if (PaintCount++ == 0) {
        UpdateWindow(*this);
        GConfig->Flush(1);
        if (!ParseParam(appCmdLine(), L"nodetect")) {
            GFileManager->Delete(L"Detected.ini", 0, 0);
            TCHAR CmdLine[256] = L"testrendev=D3DDrv.D3DRenderDevice log=Detected.log";
            TCHAR IniName[256] = L"";
            if (Parse(appCmdLine(), L"INI=", IniName, 256)) {
                appStrcat(CmdLine, L" INI=");
                appStrcat(CmdLine, IniName);
            }
            ShellExecuteX(0, L"open", GProgramFile, CmdLine, appBaseDir(), SW_SHOWNORMAL);
            for (INT Milliseconds = 30000; Milliseconds > 0; Milliseconds -= 100) {
                if (GFileManager->FileSize(L"Detected.ini") >= 0)
                    break;
                Sleep(100);
            }
        }
        RefreshList();
    }
}

// WConfigPageSafeMode::OnVideoButton
void WConfigPageSafeMode::OnVideoButton()
{
    Wizard->Advance(new WConfigPageRenderer(Wizard));
}

// WConfigPageSafeMode::WConfigPageSafeMode
WConfigPageSafeMode::WConfigPageSafeMode(WWizardDialog *InWizard)
    : WWizardPage(L"ConfigPageSafeMode", DIALOG_SAFE_MODE, InWizard), Wizard(InWizard),
      RunButton(this, BUTTON_RUN, FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnRunButton)),
      VideoButton(this, BUTTON_VIDEO, FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnVideoButton)),
      SafeOptionsButton(this, BUTTON_SAFE_OPTIONS,
          FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnSafeOptionsButton)),
      WebButton(this, BUTTON_WEB, FDelegate(this, (TDelegate)&WConfigPageSafeMode::OnWebButton))
{
}

WINDOW_FUNCTIONS(WConfigPageSafeMode)

// WConfigPageSafeMode::OnWebButton: opens the page for help and closes the wizard.
void WConfigPageSafeMode::OnWebButton()
{
    ShellExecuteX(*this, L"open", LocalizeGeneral(L"WebPage", L"Startup", 0), L"", appBaseDir(), SW_SHOWNORMAL);
    Wizard->CloseDialog(0);
}
