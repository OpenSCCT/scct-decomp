// terminal_class_name.cpp -- the window class of the base of all terminals
#include "terminal.h"
#include "window_resources.h"

// WTerminalBase::GetWindowClassName: the name of the window class, from its text.
void WTerminalBase::GetWindowClassName(TCHAR *Result)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), L"WTerminalBase");
}
