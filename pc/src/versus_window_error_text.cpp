// versus_window_error_text.cpp -- how the launcher takes in the text of a critical error
typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;

extern "C" __declspec(dllimport) DWORD __stdcall GetLastError();
extern "C" __declspec(dllimport) TCHAR *__cdecl wcsncpy(TCHAR *, const TCHAR *, unsigned int);
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *);
extern "C" __declspec(dllimport) __declspec(noreturn) void __stdcall ExitProcess(unsigned int);

class UObject {
public:
    static void StaticShutdownAfterError();
};

extern UBOOL unk_10c96908;              // cleared with GIsRunning; not identified
extern UBOOL GIsCriticalError;
extern TCHAR GErrorHist[4096];

inline INT appStrlen(const TCHAR *String)
{
    return wcslen(String);
}

// Copies at most MaxLen characters, the terminator included.
inline TCHAR *appStrncpy(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    wcsncpy(Dest, Src, MaxLen);
    Dest[MaxLen - 1] = 0;
    return Dest;
}

// Appends Src to a buffer that holds MaxLen characters.
inline TCHAR *appStrncat(TCHAR *Dest, const TCHAR *Src, INT MaxLen)
{
    INT Length = appStrlen(Dest);
    TCHAR *End = &Dest[Length];
    if ((MaxLen -= Length) > 0)
        appStrncpy(End, Src, MaxLen);
    return Dest;
}

// The class is not named in the program: an output device that keeps the error text.
class FOutputDeviceWindowsError {
public:
    virtual void VirtualSlot0();
    virtual void Serialize(const TCHAR *Text, INT Event);
    virtual void HandleError();

    INT ErrorPos;
    INT ErrorType;
};

// FOutputDeviceWindowsError::Serialize: keeps the first error, then unwinds or leaves.
void FOutputDeviceWindowsError::Serialize(const TCHAR *Text, INT Event)
{
    GetLastError();
    if (!GIsCriticalError) {
        GIsCriticalError = 1;
        ErrorType = Event;
        UObject::StaticShutdownAfterError();
        appStrncpy(GErrorHist, Text, 4096);
        appStrncat(GErrorHist, L"\r\n\r\n", 4096);
        ErrorPos = appStrlen(GErrorHist);
        if (unk_10c96908) {
            appStrncat(GErrorHist, L"History: ", 4096);
            appStrncat(GErrorHist, L": ", 4096);
        } else {
            HandleError();
        }
    }
    if (unk_10c96908)
        throw 1;
    ExitProcess(1);
}
