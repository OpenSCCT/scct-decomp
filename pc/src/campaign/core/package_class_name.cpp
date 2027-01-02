// package_class_name.cpp -- the names of window classes, which hold the name of the package
#include "app_text.h"

const TCHAR *appPackage();                                  // 0x3d2220
int appSprintf(TCHAR *Dest, const TCHAR *Format, ...);      // 0x3cb0d0

// MakeWindowClassName: puts the package and "Unreal" in front of the name of a window class. The name is invented.
void MakeWindowClassName(TCHAR *Result, const TCHAR *Base)
{
    appSprintf(Result, L"%sUnreal%s", appPackage(), Base);
}
