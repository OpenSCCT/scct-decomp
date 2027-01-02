// physics_start.cpp -- starts the physics library and gives it the memory and the log of the game
//
// The names of the functions, of the classes and of the globals are invented.
#include "../lib/havok/hk_error.h"
#include "../lib/havok/io/files.h"
#define __PLACEMENT_NEW_INLINE      // hk_array.h has the same function
#include "../core/app_strings.h"
#include "../core/containers.h"

extern "C" void *__cdecl malloc(unsigned int Size);
extern "C" void __cdecl free(void *Block);

extern void *(*hkSystemAllocate)(int Size, int Alignment);
extern void (*hkSystemFree)(void *Block);
extern int (*hkStartSystem)();                          // 0x111cf380, points to hkStartBaseSystem
extern hkCountedObject *hkTypeRegistryInstance;         // 0x1131b428

// VIEW: part of FString, to be joined with core/containers.h. Its members resize the array through Realloc here.
class FPhysicsText : public TArray<TCHAR> {
public:
    FPhysicsText() {}
    FPhysicsText(const TCHAR *Text);                                            // 0xba00
    FPhysicsText(const FPhysicsText &Other);                                    // 0xb9a0
    ~FPhysicsText() { Empty(); }                                                // 0xba70
    FPhysicsText &operator=(const FPhysicsText &Other)
    {
        if (this != &Other) {
            ArrayNum = ArrayMax = Other.Num();
            Realloc(sizeof(TCHAR));
            if (ArrayNum)
                appMemcpy(&(*this)(0), *Other, ArrayNum * sizeof(TCHAR));
        }
        return *this;
    }
    FPhysicsText &operator+=(const TCHAR *Other);                               // 0x9850
    const TCHAR *operator*() const { return Num() ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    FPhysicsText Left(INT Count) const;                                         // 0xc900
    FPhysicsText Mid(INT Start, INT Count) const;                               // 0xc960
    INT InStr(const TCHAR *Text, UBOOL bRight = 0) const;                       // 0x7d10
    FPhysicsText Replace(const TCHAR *Match, const TCHAR *Replacement) const;   // 0x178090
};

// Leaves no code behind.
inline void CheckPlace(INT Place, INT Length)
{
    if (Place == 1 && Length == 2) {
        appStrlen(L"a");
        appStrlen(L"b");
        appStrlen(L"c");
        appStrlen(L"d");
    }
}

// FString::Replace: a copy in which Replacement stands wherever Match stood. The name is invented.
inline FPhysicsText FPhysicsText::Replace(const TCHAR *Match, const TCHAR *Replacement) const
{
    FPhysicsText Rest(*this);
    FPhysicsText Result;
    INT Length = appStrlen(Match);
    // FAKEMATCH: the original has something here that left no code, probably assertions. The compiler counts it
    // when it decides which of the calls behind it are expanded.
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    CheckPlace(0, 0);
    INT Position = Rest.InStr(Match);
    while (Position >= 0) {
        Result += *Rest.Left(Position);
        Result += Replacement;
        Rest = Rest.Mid(Position + Length, Rest.Len());
        Position = Rest.InStr(Match);
    }
    Result += *Rest;
    return Result;
}

// What the physics library uses at the moment.
extern hkMemory *GPhysicsMemory;                        // 0x111fa654
extern hkFileSystem *GPhysicsFiles;                     // 0x111fa658
extern hkErrorHandler *GPhysicsErrorHandler;            // 0x111fa65c
extern hkErrorFilter *GPhysicsErrorFilter;              // 0x111fa660
extern hkCountedObject *GPhysicsTypes;                  // 0x111fa664

// AllocatePhysicsMemory: takes memory at a multiple of Alignment. The distance to the start of the block stands in
// front of it.
void *AllocatePhysicsMemory(int Size, int Alignment)
{
    BYTE *Block = (BYTE *)malloc(Size + Alignment);
    BYTE *Result = (BYTE *)((DWORD)(Block + Alignment) & ~(Alignment - 1));
    ((INT *)Result)[-1] = Result - Block;
    return Result;
}

// FreePhysicsMemory: gives back what AllocatePhysicsMemory took.
void FreePhysicsMemory(void *Block)
{
    free((BYTE *)Block - ((INT *)Block)[-1]);
}

// Receives the messages of the physics library. Table at 0x110d8794. It prepares each text for the log of the game,
// which this build does not write.
class FPhysicsErrorFilter : public hkErrorFilter {
public:
    HK_COUNTED_ALLOCATION(HK_USE_BASE)

    // FPhysicsErrorFilter::fatal: a message after which the library stops (0x178020)
    virtual void fatal(const char *severity, int id, const char *text, const char *file, int line)
    {
        FPhysicsText Text(appFromAnsi(text));
        Text = Text.Replace(L"\n", L"\r\n");
    }
    // FPhysicsErrorFilter::message: a message of the library (0x178220)
    virtual void message(const char *severity, int id, const char *text, const char *file, int line)
    {
        FPhysicsText Text(appFromAnsi(text));
        Text = Text.Replace(L"\n", L"\r\n");
    }
    // FPhysicsErrorFilter::warning: a warning of the library (0x1782e0)
    virtual void warning(const char *severity, int id, const char *text, const char *file, int line)
    {
        FPhysicsText Text(appFromAnsi(text));
        Text = Text.Replace(L"\n", L"\r\n");
    }
    virtual void setEnabled(int id, hkBool isEnabled) {}
    virtual hkBool isEnabled(int id) { return true; }
};

// StartPhysics: starts the physics library, which then uses the memory and the log of the game.
void StartPhysics()
{
    hkSystemAllocate = AllocatePhysicsMemory;
    hkSystemFree = FreePhysicsMemory;
    hkStartSystem();
    GPhysicsMemory = hkMemoryInstance;
    GPhysicsFiles = hkSingleton<hkFileSystem>::s_instance;
    GPhysicsErrorHandler = hkErrorHandlerInstance;
    GPhysicsTypes = hkTypeRegistryInstance;
    GPhysicsErrorFilter = new FPhysicsErrorFilter;
    hkErrorFilter::replaceInstance(GPhysicsErrorFilter);
}
