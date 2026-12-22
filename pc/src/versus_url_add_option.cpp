// versus_url_add_option.cpp -- adding an option to a URL
//
// FArray::Add and the text assignment stand here with their own bodies: link-time code
// generation expands the first and passes the second its operands in registers.
#include "versus_url_layout.h"

extern "C" void *__cdecl appMemcpy(void *Dest, const void *Src, INT Count);

class FMalloc {
public:
    virtual void *Malloc(DWORD Count, const TCHAR *Tag) = 0;
    virtual void *Realloc(void *Original, DWORD Count, const TCHAR *Tag) = 0;
    virtual void Free(void *Original) = 0;
};
extern FMalloc *GMalloc;

inline void *operator new(unsigned int, void *Place) { return Place; }

// FArray::Add, the function of the unit at 0x44e0
INT FArray::Add(INT Count, INT ElementSize)
{
    INT Index = ArrayNum;
    if ((ArrayNum += Count) > ArrayMax) {
        ArrayMax = ArrayNum + 3 * ArrayNum / 8 + 32;
        if (Data == 0)
            Data = GMalloc->Malloc(ArrayMax * ElementSize, L"FArray::Add");
        else
            Data = GMalloc->Realloc(Data, ArrayMax * ElementSize, L"FArray");
    }
    return Index;
}

// FString::operator=, the function of the unit at 0x4750
FString &FString::operator=(const TCHAR *Other)
{
    if (Other != (const TCHAR *)Data) {
        if (*Other == 0) {
            if (Data) {
                ArrayNum = 0;
                ArrayMax = 0;
                GMalloc->Free(Data);
                Data = 0;
            }
        } else {
            if (Data == 0) {
                ArrayMax = ArrayNum = appStrlen(Other) + 1;
                Data = GMalloc->Malloc(ArrayMax * sizeof(TCHAR), L"FString::=");
            } else {
                ArrayMax = ArrayNum = appStrlen(Other) + 1;
                Data = GMalloc->Realloc(Data, ArrayMax * sizeof(TCHAR), L"FArray");
            }
            appMemcpy(Data, Other, ArrayNum * sizeof(TCHAR));
        }
    }
    return *this;
}

// FURL::AddOption, 0x134440
void FURL::AddOption(const TCHAR *Str)
{
    INT Match = wcschr(Str, '=') ? wcschr(Str, '=') + 1 - Str : appStrlen(Str) + 1;
    INT i;
    for (i = 0; i < Op.Num(); i++) {
        if (_wcsnicmp(*Op(i), Str, Match) == 0)
            break;
    }
    if (i == Op.Num())
        new (Op.AddItem()) FString(Str);
    else
        Op(i) = Str;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_134440(FURL *URL, const TCHAR *Text)
{
    Escape(&GMalloc);
    URL->AddOption(Text);
}
