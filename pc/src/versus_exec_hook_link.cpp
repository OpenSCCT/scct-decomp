// versus_exec_hook_link.cpp -- callees of the launcher's console commands, for the link only
//
// None of these is recorded from this file. The units are in versus_exporter.cpp,
// versus_vd3r_item_0055.cpp and versus_app_linked_helpers.cpp. The first two cannot be linked
// beside the handler's other callees because each repeats helpers those already define. FDist
// differs from its unit; the comment above it says how.
#include "versus_build.h"

typedef unsigned short TCHAR;
typedef int INT;
typedef unsigned long DWORD;
typedef DWORD UBOOL;
typedef float FLOAT;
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

class FOutputDevice {
public:
    virtual void Serialize(const TCHAR *Text, INT Event);
    void Logf(const TCHAR *Format, ...);
};
extern FOutputDevice *GWarn;

struct FNameEntry {
    INT Index;
    DWORD Flags;
    FNameEntry *HashNext;
    TCHAR Name[1];
};
extern FNameEntry **NameTable;
extern TCHAR PathResult[];
INT appSprintf(TCHAR *Dest, const TCHAR *Format, ...);

class UClass;
class UObject {
public:
    virtual ~UObject();
    unsigned char unk_4[0x20 - 0x4];
    INT Name;
    UClass *Class;
    const TCHAR *GetPathName(UObject *StopOuter, TCHAR *Buffer) const;
};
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

typedef double DOUBLE;

inline DOUBLE appSqrt(DOUBLE Value) { return sqrt(Value); }
inline FLOAT Square(FLOAT A) { return A * A; }
struct FVector {
    FLOAT X, Y, Z;
    FVector() {}
    FVector(FLOAT InX, FLOAT InY, FLOAT InZ) : X(InX), Y(InY), Z(InZ) {}
    FVector operator-(const FVector &V) const { return FVector(X - V.X, Y - V.Y, Z - V.Z); }
    FLOAT SizeSquared() const { return X * X + Y * Y + Z * Z; }
    FLOAT Size() const { return appSqrt(SizeSquared()); }
};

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
                appSprintf(Result, L"%s ", NameTable[Object->Class->Name]->Name);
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
