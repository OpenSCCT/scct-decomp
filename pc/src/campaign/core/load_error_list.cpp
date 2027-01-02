// load_error_list.cpp -- the list of what went wrong while packages were loaded
//
// 0x403ee0 (ULinkerLoad::VerifyImport) fills the list. All names are invented.
#include "app_text.h"
#include "containers.h"

// The removal of characters, without the loop over destructors that characters do not have.
// VIEW: part of TArray, to be joined with containers.h
template<> inline void TArray<TCHAR>::Remove(INT Index, INT Count)
{
    TArrayStorage<TCHAR>::Remove(Index, Count, sizeof(TCHAR));
}

// One line of the list, 16 bytes
struct FLoadError {
    INT Type;
    FString Text;

    FLoadError(INT InType, const TCHAR *InText);
    UBOOL operator==(const FLoadError &Other) const;
};

// The new element of the list. The bytes show it in line while larger functions stay calls.
// VIEW: part of operator new(TArray), to be joined with containers.h
template<> __forceinline void *operator new(unsigned int, TArray<FLoadError> &Array)
{
    INT Index = Array.Add();
    return &Array(Index);
}

static TArray<FLoadError> GLoadErrors;  // 0x1123282c

// FLoadError::operator== (0x3d24a0): the same kind and the same text
inline UBOOL FLoadError::operator==(const FLoadError &Other) const
{
    return Type == Other.Type && Text == Other.Text;
}

// FLoadError::FLoadError (0x3d29c0): a line of the list
inline FLoadError::FLoadError(INT InType, const TCHAR *InText)
{
    Type = InType;
    Text = InText;
}

// AddLoadError (0x3d2b90): adds a line that the list does not have yet
void AddLoadError(INT Type, const TCHAR *Fmt, ...)
{
    TCHAR Text[4096] = L"";
    GET_VARARGS(Text, ARRAY_COUNT(Text), Fmt);
    INT i = 0;
    while (i < GLoadErrors.Num()) {
        if (GLoadErrors(i) == FLoadError(Type, Text))
            return;
        i++;
    }
    new(GLoadErrors) FLoadError(Type, Text);
}

// TArray<FLoadError>::Empty (0x3d3160): removes all lines and keeps room for some
template void TArray<FLoadError>::Empty(INT Slack);
