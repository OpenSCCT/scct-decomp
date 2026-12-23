// kept_text.h -- text that the program reads from writable data, where a literal does not reach it
// (Versus)
#ifndef VERSUS_LIB_CRT_KEPT_TEXT_H
#define VERSUS_LIB_CRT_KEPT_TEXT_H

#include "../../../unreal_types.h"

extern const TCHAR FSArrayTag[];  // "FSArray"
extern const TCHAR FSArrayAddTag[];  // "FSArray::Add"
extern const ANSICHAR SpaceText[];
extern const TCHAR Text_Empty[];  // L"", kept in writable data
extern const TCHAR EmptyText[];  // the pooled empty string FString shows when it is empty
extern const TCHAR GNoTravelText[];  // name invented
extern TCHAR AddressUrlFormat[];  // L"%s:%i", kept in writable data
extern const TCHAR NewTag[];  // L"new", the tag of every allocation here
extern const TCHAR NewObjectItemCaption[];
extern const TCHAR appMsgf_Empty[];
extern const TCHAR appMsgf_MessageYesNo[];
extern const TCHAR appMsgf_MessageOkCancel[];
extern const TCHAR appMsgf_MessageOk[];
extern const TCHAR Text_FStringEmpty[];  // L"" used by FString::operator*
extern const TCHAR Text_IdenticalEmpty[];  // L"" in UStrProperty::Identical
extern const TCHAR Text_QuotedFmt[];  // L"\"%s\""
extern const TCHAR Str_58130_A[];
extern const TCHAR Str_58130_B[];
extern const TCHAR Str_58130_C[];
extern const TCHAR Str_58130_D[];
extern const TCHAR Str_Dot[];
extern const TCHAR Str_None[];
extern TCHAR FileLog_Extension[];
extern const TCHAR WrapStringToArray_DefaultEOL[];
extern const TCHAR HHitProxy_Name[];  // L"HHitProxy"
extern const TCHAR HActor_Name[];  // L"HActor"
extern const TCHAR HBspSurf_Name[];  // L"HBspSurf"
extern const TCHAR EmptyMeshName[];
extern const TCHAR GLineTerminator[];  // retail L"\r\n" in writable .data
extern const TCHAR KeyNameInitEmpty[];
extern const TCHAR KeyNameCmpEmpty[];
extern const TCHAR KeyBindingInitEmpty[];
extern const TCHAR KeyNameFmt[];  // L"KEYNAME %i"
extern const TCHAR KeyBindingFmt[];  // L"KEYBINDING %s"
extern const TCHAR NoEntryText[];  // L"", retail keeps this copy for this use
extern TCHAR GameTitle[];
extern TCHAR PSX2Version[];
extern TCHAR PSX2Format[];
extern TCHAR XBOXVersion[];
extern TCHAR XBOXFormat[];
extern TCHAR PCVersion[];
extern TCHAR PCFormat[];
extern TCHAR EmptyVersion[];

#endif
