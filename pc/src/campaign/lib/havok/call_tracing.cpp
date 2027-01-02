// call_tracing.cpp -- the functions of hkStackTracer with its data in the order of the image
//
// stack_tracer.cpp has the same class. Here every global has a section of its own because a record needs that.
// The types and the functions of Windows carry their documented names. The other names are invented.
#include <stdio.h>
#include <string.h>
#include "../win32/kernel32.h"
#include "stack_tracer.h"

typedef int BOOL;
typedef unsigned long DWORD;

// The registers of a thread.
struct CONTEXT {
    enum { FULL = 0x10007 };

    DWORD ContextFlags;
    DWORD Dr0, Dr1, Dr2, Dr3, Dr6, Dr7;
    unsigned char FloatSave[112];
    DWORD SegGs, SegFs, SegEs, SegDs;
    DWORD Edi, Esi, Ebx, Edx, Ecx, Eax;
    DWORD Ebp, Eip, SegCs, EFlags, Esp, SegSs;
    unsigned char ExtendedRegisters[512];
};

struct ADDRESS {
    enum { MODE_FLAT = 3 };

    DWORD Offset;
    unsigned short Segment;
    int Mode;
};

struct STACKFRAME {
    ADDRESS AddrPC;
    ADDRESS AddrReturn;
    ADDRESS AddrFrame;
    ADDRESS AddrStack;
    void* FuncTableEntry;
    DWORD Params[4];
    BOOL Far;
    BOOL Virtual;
    DWORD Reserved[3];
    DWORD KdHelp[19];
};

struct IMAGEHLP_SYMBOL {
    DWORD SizeOfStruct;
    DWORD Address;
    DWORD Size;
    DWORD Flags;
    DWORD MaxNameLength;
    char Name[1];
};

struct IMAGEHLP_LINE {
    DWORD SizeOfStruct;
    void* Key;
    DWORD LineNumber;
    char* FileName;
    DWORD Address;
};

typedef BOOL(__stdcall* SymInitializeFunction)(HANDLE process, const char* searchPath, BOOL invadeProcess);
typedef DWORD(__stdcall* SymGetOptionsFunction)();
typedef DWORD(__stdcall* SymSetOptionsFunction)(DWORD options);
typedef BOOL(__stdcall* SymGetSymFromAddrFunction)(HANDLE process, DWORD address, DWORD* displacement, IMAGEHLP_SYMBOL* symbol);
typedef BOOL(__stdcall* StackWalkFunction)(DWORD machine, HANDLE process, HANDLE thread, STACKFRAME* frame, void* context,
    void* readMemory, void* getFunctionTable, void* getModuleBase, void* translateAddress);
typedef void*(__stdcall* SymFunctionTableAccessFunction)(HANDLE process, DWORD address);
typedef DWORD(__stdcall* SymGetModuleBaseFunction)(HANDLE process, DWORD address);
typedef BOOL(__stdcall* SymGetLineFromAddrFunction)(HANDLE process, DWORD address, DWORD* displacement, IMAGEHLP_LINE* line);

extern "C" {
__declspec(dllimport) HANDLE __stdcall LoadLibraryA(const char* fileName);
__declspec(dllimport) BOOL __stdcall FreeLibrary(HANDLE module);
__declspec(dllimport) void* __stdcall GetProcAddress(HANDLE module, const char* name);
__declspec(dllimport) HANDLE __stdcall GetCurrentProcess();
__declspec(dllimport) HANDLE __stdcall GetCurrentThread();
__declspec(dllimport) BOOL __stdcall GetThreadContext(HANDLE thread, CONTEXT* context);
}

enum { SYMOPT_LOAD_LINES = 0x10, IMAGE_FILE_MACHINE_I386 = 0x14c };

// All tracers share the functions of the library imagehlp.dll.
#pragma data_seg(".data$1")
static SymGetLineFromAddrFunction s_symGetLineFromAddr = 0; // 0x1131b454
#pragma data_seg(".data$2")
static SymGetModuleBaseFunction s_symGetModuleBase = 0; // 0x1131b458
#pragma data_seg(".data$3")
static SymFunctionTableAccessFunction s_symFunctionTableAccess = 0; // 0x1131b45c
#pragma data_seg(".data$4")
static StackWalkFunction s_stackWalk = 0; // 0x1131b460
#pragma data_seg(".data$5")
static SymGetSymFromAddrFunction s_symGetSymFromAddr = 0; // 0x1131b464
#pragma data_seg(".data$6")
static SymSetOptionsFunction s_symSetOptions = 0; // 0x1131b468
#pragma data_seg(".data$7")
static SymGetOptionsFunction s_symGetOptions = 0; // 0x1131b46c
#pragma data_seg(".data$8")
static SymInitializeFunction s_symInitialize = 0; // 0x1131b470
#pragma data_seg(".data$9")
static int s_numTracers = 0; // 0x1131b474
#pragma data_seg(".data$10")
static HANDLE s_library = 0; // 0x1131b478
#pragma data_seg()

// The last tracer lets the library go.
hkStackTracer::~hkStackTracer()
{
    if (--s_numTracers == 0) {
        s_symInitialize = 0;
        s_symGetOptions = 0;
        s_symSetOptions = 0;
        s_symGetSymFromAddr = 0;
        s_stackWalk = 0;
        s_symFunctionTableAccess = 0;
        s_symGetModuleBase = 0;
        s_symGetLineFromAddr = 0;
        FreeLibrary(s_library);
        s_library = 0;
    }
}

void hkStackTracer::printStackTrace(const int* trace, int length, PrintFunction print, void* context)
{
    HANDLE process = GetCurrentProcess();
    for (int i = 0; i < length; ++i) {
        DWORD address = trace[i];
        char symbolBuffer[2048];
        IMAGEHLP_SYMBOL* symbol = (IMAGEHLP_SYMBOL*)symbolBuffer;
        memset(symbol, 0, sizeof(IMAGEHLP_SYMBOL));
        symbol->SizeOfStruct = sizeof(IMAGEHLP_SYMBOL);
        symbol->MaxNameLength = sizeof(symbolBuffer) - sizeof(IMAGEHLP_SYMBOL);
        DWORD displacement = 0;
        if (!s_symGetSymFromAddr(process, address, &displacement, symbol)) {
            strcpy(symbol->Name, "(unknown)");
        } else if (strcmp(symbol->Name, "WinMain") == 0) {
            break;
        }
        IMAGEHLP_LINE line;
        memset(&line, 0, sizeof(line));
        line.SizeOfStruct = sizeof(line);
        s_symGetLineFromAddr(process, address, &displacement, &line);
        char text[2048];
        _snprintf(text, sizeof(text), "%s(%i):'%s'\n", line.FileName, line.LineNumber, symbol->Name);
        print(text, context);
    }
    print("-------------------------------------------------------------------\n\n", context);
}

int hkStackTracer::getStackTrace(int* trace, int maxLength)
{
    HANDLE process = GetCurrentProcess();
    HANDLE thread = GetCurrentThread();
    CONTEXT context;
    memset(&context, 0, sizeof(context));
    context.ContextFlags = CONTEXT::FULL;
    GetThreadContext(thread, &context);
    STACKFRAME frame;
    memset(&frame, 0, sizeof(frame));
    frame.AddrPC.Offset = context.Eip;
    frame.AddrPC.Mode = ADDRESS::MODE_FLAT;
    frame.AddrFrame.Offset = context.Ebp;
    frame.AddrFrame.Mode = ADDRESS::MODE_FLAT;
    // The first call is this function.
    int length;
    for (length = -1; length < maxLength; ++length) {
        if (!s_stackWalk(IMAGE_FILE_MACHINE_I386, process, thread, &frame, &context, 0, s_symFunctionTableAccess,
                s_symGetModuleBase, 0)) {
            break;
        }
        if (length >= 0) {
            trace[length] = frame.AddrPC.Offset;
        }
    }
    return length;
}

// The first tracer loads the library and looks its functions up by name.
hkStackTracer::hkStackTracer()
{
    if (s_library == 0) {
        s_library = LoadLibraryA("imagehlp.dll");
        s_numTracers = 1;
        s_symInitialize = (SymInitializeFunction)GetProcAddress(s_library, "SymInitialize");
        s_symGetOptions = (SymGetOptionsFunction)GetProcAddress(s_library, "SymGetOptions");
        s_symSetOptions = (SymSetOptionsFunction)GetProcAddress(s_library, "SymSetOptions");
        s_symGetSymFromAddr = (SymGetSymFromAddrFunction)GetProcAddress(s_library, "SymGetSymFromAddr");
        s_stackWalk = (StackWalkFunction)GetProcAddress(s_library, "StackWalk");
        s_symFunctionTableAccess = (SymFunctionTableAccessFunction)GetProcAddress(s_library, "SymFunctionTableAccess");
        s_symGetModuleBase = (SymGetModuleBaseFunction)GetProcAddress(s_library, "SymGetModuleBase");
        s_symGetLineFromAddr = (SymGetLineFromAddrFunction)GetProcAddress(s_library, "SymGetLineFromAddr");
        s_symInitialize(GetCurrentProcess(), 0, true);
        s_symSetOptions(s_symGetOptions() | SYMOPT_LOAD_LINES);
    } else {
        ++s_numTracers;
    }
}
