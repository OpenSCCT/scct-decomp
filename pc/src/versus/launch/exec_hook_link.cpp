// exec_hook_link.cpp -- callees of the launcher's console commands, for the link only
//
// None of these is recorded from this file. The units are in object/exporter_find_exporter.cpp,
// core/platform_windows.cpp and core/app_linked_helpers.cpp. The first two cannot be linked
// beside the handler's other callees because each repeats helpers those already define. FDist
// differs from its unit; the comment above it says how.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/feedback_context.h"
#include "../classes/object_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"

typedef void *HANDLE;
typedef struct HWND__ *HWND;

#define GMEM_DDESHARE 0x2000
#define CF_UNICODETEXT 13

extern "C" {
__declspec(dllimport) HWND __stdcall GetActiveWindow();
__declspec(dllimport) int __stdcall OpenClipboard(HWND Window);
__declspec(dllimport) int __stdcall EmptyClipboard();
__declspec(dllimport) int __stdcall CloseClipboard();
__declspec(dllimport) HANDLE __stdcall SetClipboardData(unsigned int Format, HANDLE Memory);
__declspec(dllimport) HANDLE __stdcall GlobalAlloc(unsigned int Flags, DWORD Size);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
double __cdecl sqrt(double Value);
}
#pragma intrinsic(sqrt)

extern FNameEntry **NameTable;
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class UClass;
class UClass : public UObject {
public:
    UClass *SuperField;
};

class UExporter : public UObject {
public:
    virtual UBOOL ExportText(UObject *Object, const TCHAR *Type, FOutputDevice &Out,
        FOutputDevice *Warn);
    static UExporter *FindExporter(UObject *Object, const TCHAR *FileType);
    static void ExportToOutputDevice(UObject *Object, UExporter *InExporter, FOutputDevice &Out,
        const TCHAR *FileType, INT Indent);
    INT TextIndent;
};

inline DOUBLE appSqrt(DOUBLE Value) { return sqrt(Value); }
inline FLOAT Square(FLOAT A) { return A * A; }

void appFailAssert();

// FDist
//
// FAKEMATCH: the original has no call here. The handler's code shows a link that did not know this
// function leaves EDX alone, and a call that is never made is what gives the same effect.
__declspec(noinline) FLOAT FDist(const FVector &V1, const FVector &V2)
{
    FVector Delta = V2 - V1;
    if (Delta.X != Delta.X)
        appFailAssert();
    return appSqrt(Delta.X * Delta.X + Delta.Y * Delta.Y + Delta.Z * Delta.Z);
}

// appClipboardCopy
__declspec(noinline) void appClipboardCopy(const TCHAR *Str)
{
    if (OpenClipboard(GetActiveWindow())) {
        EmptyClipboard();
        HANDLE Memory = GlobalAlloc(GMEM_DDESHARE, sizeof(TCHAR) * (wcslen(Str) + 1));
        wcscpy((TCHAR *)Memory, Str);
        SetClipboardData(CF_UNICODETEXT, Memory);
        CloseClipboard();
    }
}

// UExporter::ExportToOutputDevice
__declspec(noinline) void UExporter::ExportToOutputDevice(UObject *Object, UExporter *InExporter,
    FOutputDevice &Out, const TCHAR *FileType, INT Indent)
{
    UExporter *Exporter = InExporter;
    if (!Exporter) {
        Exporter = FindExporter(Object, FileType);
        if (!Exporter) {
            TCHAR *Result = PathResult;
            if (Object) {
                appSprintf(Result, L"%s ", NameTable[Object->Class->Name.GetIndex()]->Name);
                Object->GetPathName(0, Result + wcslen(Result));
            } else
                wcscpy(Result, L"None");
            GWarn->Logf(L"No %s exporter found for %s", FileType, Result);
            return;
        }
    }
    INT SavedIndent = Exporter->TextIndent;
    Exporter->TextIndent = Indent;
    Exporter->ExportText(Object, FileType, Out, GWarn);
    Exporter->TextIndent = SavedIndent;
    if (!InExporter)
        delete Exporter;
}
