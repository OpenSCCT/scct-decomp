// input_commands.h -- the commands a key binding is compiled into, and how they are parsed
//
// Retail names none of these classes. Their names are invented from the keyword that builds each
// one, and so are the lookups' names.
#ifndef VERSUS_INPUT_INPUT_COMMANDS_H
#define VERSUS_INPUT_INPUT_COMMANDS_H

#include "input_bindings.h"
#include "input_command_types.h"

inline void *operator new(unsigned int, void *Mem) { return Mem; }
inline void *appMalloc(DWORD Count, const TCHAR *Tag) { return GMalloc->Malloc(Count, Tag); }
inline void *operator new(unsigned int Size) { return appMalloc(Size, L"new"); }
inline void operator delete(void *Ptr) { GMalloc->Free(Ptr); }
inline INT appStrlen(const TCHAR *Text) { return static_cast<INT>(wcslen(Text)); }
inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }

UBOOL ParseLine(const TCHAR **Stream, TCHAR *Result, INT MaxLen, UBOOL Exact);
UBOOL ParseCommand(const TCHAR **Stream, const TCHAR *Match);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, FLOAT &Value);
UBOOL Parse(const TCHAR *Stream, const TCHAR *Match, INT &Value);
INT ExtractNumberMarker_11960(TCHAR *Text);

inline DWORD GetTypeHash(const FName &Name) { return Name.Index; }

// A hash table from names to property offsets.
class FKeyMapBase {
public:
    struct TPair {
        TPair(const FName &InKey, const INT &InValue) : Key(InKey), Value(InValue) {}

        INT HashNext;
        FName Key;
        INT Value;
    };

    // The pairs own their memory, as an engine array does.
    class TPairArray : public TArray<TPair> {
    public:
        TPairArray() { Data = 0; ArrayNum = 0; ArrayMax = 0; }
        ~TPairArray() { FArray::Remove(0, ArrayNum, sizeof(TPair)); }
    };

    FKeyMapBase();
    INT &Set(const FName &Key, const INT &Value);
    INT FindRef(const FName &Key);
    INT &Add(const FName &Key, const INT &Value);
    void Rehash();

    TPairArray Pairs;
    INT *Hash;
    INT HashCount;
};
class FKeyMap : public FKeyMapBase {
};
extern FKeyMap *GButtonOffsets;
extern FKeyMap *GAxisOffsets;

INT FindButtonOffset(FName Name);
INT FindAxisOffset(FName Name);

#endif
