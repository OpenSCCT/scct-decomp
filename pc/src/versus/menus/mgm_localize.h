#ifndef VERSUS_MENUS_MGM_LOCALIZE_H
#define VERSUS_MENUS_MGM_LOCALIZE_H

#include "../../unreal_types.h"

class FName;

// The package and section that a menu text is looked up in without a section of its own.
extern const TCHAR *GMgmLocalizationPackage;
extern const TCHAR *GMgmLocalizationSection;

const TCHAR *LocalizeMgm(FName Name);
const TCHAR *LocalizeMgm(FName Key, FName Section);

#endif
