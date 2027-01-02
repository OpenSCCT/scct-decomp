// app_text.h -- further text functions of the engine: searching, parsing and the ring of temporary buffers
#ifndef CAMPAIGN_CORE_APP_TEXT_H
#define CAMPAIGN_CORE_APP_TEXT_H

#include "app_strings.h"

class FArchive;
class FString;
class UClass;
class UObject;
struct FGuid;
struct FName;

TCHAR appToLower(TCHAR Ch);                                     // 0x9190
TCHAR *appStrupr(TCHAR *Text);                                  // 0x3cae80
ANSICHAR *appStrupr(ANSICHAR *Text);                            // 0x3cae90
__int64 appAtoi64(const TCHAR *Str);                            // 0x3caeb0
INT appStrtoi(const TCHAR *Start, TCHAR **End, INT Base);       // 0x3caee0
INT appStrncmp(const TCHAR *A, const TCHAR *B, INT Count);      // 0x3caef0
const TCHAR *appStrchr(const TCHAR *Text, TCHAR Ch);            // 0x3cae00
INT appStrnicmp(const TCHAR *A, const TCHAR *B, INT Count);     // 0x3caf00
TCHAR *appStrncat(TCHAR *Dest, const TCHAR *Src, INT MaxLen);   // 0x3cb090
const TCHAR *appStristr(const TCHAR *Text, const TCHAR *Find);  // 0x3cb0f0: capitals or not
const TCHAR *appStrfind(const TCHAR *Text, const TCHAR *Find);  // 0x3cb5a0: only where a word starts
const TCHAR *appSpc(INT Num);                                   // 0x3cb660: Num blanks

// The next of 256 temporary buffers of 1024 characters, empty.
TCHAR *appStaticString1024();                                   // 0x3cb530
ANSICHAR *appAnsiStaticString1024();                            // 0x3cb560
extern TCHAR GStaticStrings[256][1024];                         // 0x11254f50, name invented
extern DWORD GStaticStringIndex;                                // 0x112d4f50, name invented

FArchive &operator<<(FArchive &Ar, FString &String);           // 0x3ce480

bool IsFolderWritable(const TCHAR *Folder);                      // 0x3cb260, name invented
const TCHAR *appDataFolder();                                   // 0x3ca070, name invented: such as "Data\\"
const ANSICHAR *appAnsiDataFolder();                            // 0x3ca1b0, name invented
const TCHAR *appPackageExtension();                             // 0x3ca300, name invented: such as ".u"
UBOOL appIsPureAnsi(const TCHAR *Str);                          // 0x3cb450
const ANSICHAR *appToAnsi(const TCHAR *Str);                    // 0x3ccc70
const ANSICHAR *appToAnsi(const ANSICHAR *Str);                 // 0x3ccd20

DWORD appMemCrc(const void *Data, INT Length, DWORD Crc);       // 0x3cb770
DWORD appStrCrc(const TCHAR *Data);                             // 0x3cb7b0
DWORD appStrCrcCaps(const TCHAR *Data);                         // 0x3cb820

// Values behind Match in a line such as "NAME=Value". A result of 0 leaves the value alone.
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, TCHAR *Value, INT MaxLen);         // 0x3cb9f0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FString &Value);
UBOOL ParseParam(const TCHAR *Stream, const TCHAR *Param);      // 0x3cbae0: whether the text has the switch -Param
const TCHAR *appCmdLine();                                      // 0x3ccbd0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, __int64 &Value);                   // 0x3cbb40
UBOOL ParseObject(const TCHAR *Stream, const TCHAR *Match, UClass *Type, UObject *&Value, UObject *Outer);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FName &Value);                     // 0x3cbd20
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, DWORD &Value);                     // 0x3cbda0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, BYTE &Value);                      // 0x3cbdf0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, signed char &Value);               // 0x3cbe50
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, _WORD &Value);                     // 0x3cbeb0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, short &Value);                     // 0x3cbf10
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);                     // 0x3cbf70
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);                       // 0x3cbfb0
UBOOL ParseUBOOL(const TCHAR *Stream, const TCHAR *Match, UBOOL &Value);                // 0x3cbff0
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FGuid &Value);                     // 0x3cc0c0

// These move Stream behind what they have read.
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);                           // 0x3cc1b0
void ParseNext(const TCHAR **Stream);                                                   // 0x3cc260
UBOOL ParseToken(const TCHAR *&Str, TCHAR *Result, INT MaxLen, UBOOL UseEscape);        // 0x3cc2c0
UBOOL ParseLine(const TCHAR **Stream, TCHAR *Result, INT MaxLen, UBOOL Exact);          // 0x3cc3b0

// The text of a key in the .int files of a language, or in those of the language "int". A LangExt of 0 stands for the
// language that is set. Without a text the result names the place that lacks it, unless it is optional.
const TCHAR *Localize(const TCHAR *Section, const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt,
                      UBOOL Optional, UBOOL bPlatformFolder);                          // 0x3cc4b0
const TCHAR *LocalizeError(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt);       // 0x3cc600
const TCHAR *LocalizeProgress(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt);
const TCHAR *LocalizeQuery(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt);
const TCHAR *LocalizeGeneral(const TCHAR *Key, const TCHAR *Package, const TCHAR *LangExt);
// The same with keys in one-byte characters.
const TCHAR *Localize(const ANSICHAR *Section, const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt,
                      UBOOL Optional, UBOOL bPlatformFolder);                           // 0x3cdb50
const TCHAR *LocalizeError(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt);    // 0x3cdb90
const TCHAR *LocalizeProgress(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt); // 0x3cdbc0
const TCHAR *LocalizeQuery(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt);    // 0x3cdbf0
const TCHAR *LocalizeGeneral(const ANSICHAR *Key, const TCHAR *Package, const TCHAR *LangExt);  // 0x3cdc20

inline UBOOL appIsUpper(TCHAR Ch) { return Ch >= 'A' && Ch <= 'Z'; }
inline UBOOL appIsAlpha(TCHAR Ch) { return (Ch >= 'a' && Ch <= 'z') || (Ch >= 'A' && Ch <= 'Z'); }
inline UBOOL appIsDigit(TCHAR Ch) { return Ch >= '0' && Ch <= '9'; }
inline UBOOL appIsAlnum(TCHAR Ch) { return appIsAlpha(Ch) || appIsDigit(Ch); }

#endif // CAMPAIGN_CORE_APP_TEXT_H
