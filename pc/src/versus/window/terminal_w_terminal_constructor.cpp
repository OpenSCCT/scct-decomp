// terminal_w_terminal_constructor.cpp -- constructors of the Window package's terminal and log
// windows

#include "controls.h"
#include "../build.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Source);

extern "C" __declspec(dllimport) UINT __stdcall RegisterWindowMessageW(const TCHAR *Name);
extern "C" __declspec(dllimport) UINT __stdcall RegisterWindowMessageA(const char *Name);
extern "C" void *__cdecl _alloca(unsigned int Size);

// The Window package is built for a Unicode system; the ANSI call of each pair is never made, but
// its stack storage still gives the calling function a frame pointer.
#define GUnicodeOS 1
INT winGetSizeANSI(const TCHAR *Source);
ANSICHAR *winToANSI(ANSICHAR *Dest, const TCHAR *Source, INT Count);
#define TCHAR_TO_ANSI(str) \
    winToANSI((ANSICHAR *)_alloca(winGetSizeANSI(str)), str, winGetSizeANSI(str))
#define TCHAR_CALL_OS(funcW, funcA) (GUnicodeOS ? (funcW) : (funcA))
#define RegisterWindowMessageX(Name) \
    TCHAR_CALL_OS(RegisterWindowMessageW(Name), RegisterWindowMessageA(TCHAR_TO_ANSI(Name)))

// WControl::WControl: registers the control with its owner, under the next free id when none is
// given.
__declspec(noinline) WControl::WControl(WWindow *InOwnerWindow, INT InId, WNDPROC InSuperProc)
    : WWindow(FName(NAME_None), InOwnerWindow), WindowDefWndProc(InSuperProc)
{
    ControlId = InId ? InId : InOwnerWindow->NextControlId++;
    OwnerWindow->Controls.AddItem(this);
}

// WTerminal::WTerminal: an empty terminal of 256 lines that shows a prompt.
WTerminal::WTerminal(FName InPersistentName, WWindow *InOwnerWindow)
    : WTerminalBase(InPersistentName, InOwnerWindow), Display(this), Exec(0), MaxLines(256),
      SlackLines(64), Shown(0)
{
    wcscpy(Typing, L">");
}

// WLog::WLog: the log window; its icon reports back through a message of its own.
WLog::WLog(const TCHAR *InLogFilename, FArchive *&InLogAr, FName InPersistentName,
    WWindow *InOwnerWindow)
    : WTerminal(InPersistentName, InOwnerWindow),
      NotifyMessage(RegisterWindowMessageX(L"UnrealNidMessage")), LogAr(InLogAr),
      LogFilename(InLogFilename)
{
}

// Scaffolding for the link, not part of the unit.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_5330(void **Mem, FName *Names, WWindow *Owner)
{
    new (Mem[0]) WTerminal(Names[0], Owner);
    new (Mem[1]) WTerminal(Names[1], Owner);
    new (Mem[2]) WTerminal(Names[2], 0);
}
void Driver_54f0(void **Mem, FName *Names, WWindow *Owner, const TCHAR *Text, FArchive *&File)
{
    new (Mem[0]) WLog(Text, File, Names[0], Owner);
    new (Mem[1]) WLog(Text, File, Names[1], Owner);
}

// Not recorded sources. The constructors' unwind code calls these destructors.

// The link reads the functions below as context. Other sources record them.

// WTerminalBase::~WTerminalBase
WTerminalBase::~WTerminalBase()
{
    MaybeDestroy();
}

// WTerminal::~WTerminal
WTerminal::~WTerminal()
{
    MaybeDestroy();
}
