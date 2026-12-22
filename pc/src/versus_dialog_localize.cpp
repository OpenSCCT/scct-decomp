// versus_dialog_localize.cpp -- translates the texts of a dialog's controls
#include "versus_property_items.h"

#define WM_SETTEXT 0x000c
#define WM_GETTEXT 0x000d
// Five copies of each button text follow one another in the executable: one for the Unicode call
// and four for the ANSI call, which therefore tests its text for null.
#undef TCHAR_TO_ANSI
#define TCHAR_TO_ANSI(str) \
    ((str) ? winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str)) : 0)
#define SendMessageLX(Window, Message, wParam, Text) \
    TCHAR_CALL_OS(SendMessageX(Window, Message, wParam, (LONG)(Text)), \
        SendMessageX(Window, Message, wParam, (LONG)TCHAR_TO_ANSI(Text)))

const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package,
    const TCHAR *LangExt = 0, UBOOL bOptional = 0);
const TCHAR *LineFormat(const TCHAR *Source);

// Where the texts of a dialog are looked up; the name is ours.
struct FLocalizeSource {
    const TCHAR *Section;
    const TCHAR *Package;
};

// LocalizeTextEnumProc: a control whose text is an IDC_ key gets the text the key names. The
// retail names of the OK and Cancel buttons are written out.
INT __stdcall LocalizeTextEnumProc(HWND Window, LONG Param)
{
    FString Key;
    TCHAR Text[1024] = L"";
    SendMessageX(Window, WM_GETTEXT, 1024, (LONG)Text);
    Key = Text;
    if (FString(Key).Left(4) == L"IDC_") {
        const FLocalizeSource *Source = reinterpret_cast<const FLocalizeSource *>(Param);
        SendMessageLX(Window, WM_SETTEXT, 0,
            LineFormat(Localize(Source->Section, *Key, Source->Package)));
    } else if (Key == L"IDOK") {
        SendMessageLX(Window, WM_SETTEXT, 0, LineFormat(L"Ok"));
    } else if (Key == L"IDCANCEL") {
        SendMessageLX(Window, WM_SETTEXT, 0, LineFormat(L"Cancel"));
    }
    SendMessageX(Window, WM_SETFONT, (UINT)GetStockObject(DEFAULT_GUI_FONT), 1);
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LocalizeText()
{
    Escape(&GMalloc);
    Escape((void *)LocalizeTextEnumProc);
}
