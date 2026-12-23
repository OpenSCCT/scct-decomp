// localize_source.h -- where the texts of a dialog are looked up (Versus)
#ifndef VERSUS_CORE_LOCALIZE_SOURCE_H
#define VERSUS_CORE_LOCALIZE_SOURCE_H

class WWindow;

// The argument of LocalizeTextEnumProc; the name is ours.
struct FLocalizeSource {
    const TCHAR *Section;
    const TCHAR *Package;
    WWindow *Window;
};

#endif
