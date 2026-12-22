// versus_fstring_serialize.cpp -- read or write a string through an archive
#include "versus_file_manager.h"

// FArray::Realloc
class FReallocArray : public FArray {
public:
    void Realloc(INT ElementSize);
};

struct FCompactIndex {
    INT Value;
    friend FArchive &operator<<(FArchive &Ar, FCompactIndex &Index);
};

TCHAR StringLoadTag[] = L"operator<<(FString)";

inline INT Abs(INT Value) { return Value >= 0 ? Value : -Value; }
inline ANSICHAR ToAnsi(TCHAR Ch)
{
    if (Ch >= 0x100)
        return 0x7f;
    return static_cast<ANSICHAR>(Ch);
}
inline TCHAR FromAnsi(BYTE Ch) { return Ch; }
inline UBOOL appIsPureAnsi(const TCHAR *Text)
{
    for (; *Text; Text++)
        if (*Text > 0xff)
            return 0;
    return 1;
}
inline TCHAR &CharOf(FString &Text, INT Index) { return static_cast<TCHAR *>(Text.Data)[Index]; }

// The archive version from which text is combined with its position in the file.
enum { VER_ScrambledText = 0xaf };

// operator<<
__declspec(noinline) FArchive &operator<<(FArchive &Ar, FString &Text)
{
    Ar.CountBytes(Text.ArrayNum * sizeof(TCHAR), Text.ArrayMax * sizeof(TCHAR));
    INT SaveNum = appIsPureAnsi(*Text) ? Text.Num() : -Text.Num();
    Ar << reinterpret_cast<FCompactIndex &>(SaveNum);
    INT i;
    if (Ar.IsLoading()) {
        if (Ar.ArMaxSerializeSize && Abs(SaveNum) > Ar.ArMaxSerializeSize) {
            Ar.ArIsError = 1;
            Ar.ArIsCriticalError = 1;
            return Ar;
        }
        Text.ArrayMax = Text.ArrayNum = Abs(SaveNum);
        if (!Text.Data && Text.ArrayMax)
            Text.Data = GMalloc->Malloc(Text.ArrayMax * sizeof(TCHAR), StringLoadTag);
        else if (Text.Data && !Text.ArrayMax) {
            GMalloc->Free(Text.Data);
            Text.Data = 0;
        } else if (Text.Data)
            static_cast<FReallocArray &>(static_cast<FArray &>(Text)).Realloc(sizeof(TCHAR));
        if (SaveNum >= 0) {
            if (Ar.Ver() >= VER_ScrambledText) {
                for (i = 0; i < Text.Num(); i++) {
                    BYTE Ch;
                    Ar.ByteOrderSerialize(&Ch, 1);
                    INT Key = Ar.Tell() - 1;
                    if (Key > 0)
                        Ch ^= Key;
                    CharOf(Text, i) = FromAnsi(Ch);
                }
            } else {
                for (i = 0; i < Text.Num(); i++) {
                    BYTE Ch;
                    Ar.ByteOrderSerialize(&Ch, 1);
                    CharOf(Text, i) = FromAnsi(Ch);
                }
            }
        } else {
            if (Ar.Ver() >= VER_ScrambledText) {
                for (i = 0; i < Text.Num(); i++) {
                    TCHAR Ch;
                    Ar.ByteOrderSerialize(&Ch, sizeof(TCHAR));
                    INT Key = Ar.Tell() - 1;
                    if (Key > 0)
                        Ch ^= Key;
                    CharOf(Text, i) = Ch;
                }
            } else {
                for (i = 0; i < Text.Num(); i++) {
                    TCHAR Ch;
                    Ar.ByteOrderSerialize(&Ch, sizeof(TCHAR));
                    CharOf(Text, i) = Ch;
                }
            }
        }
        if (Ar.IsLoading() && Text.Num() == 1) {
            Text.ArrayNum = 0;
            if (Text.Data) {
                GMalloc->Free(Text.Data);
                Text.Data = 0;
                Text.ArrayMax = 0;
            }
        }
    } else {
        if (SaveNum >= 0) {
            if (Ar.Ver() >= VER_ScrambledText) {
                for (i = 0; i < Text.Num(); i++) {
                    BYTE Ch = ToAnsi(CharOf(Text, i));
                    INT Key = Ar.Tell();
                    if (Key > 0)
                        Ch ^= Key;
                    Ar.ByteOrderSerialize(&Ch, 1);
                }
            } else {
                for (i = 0; i < Text.Num(); i++) {
                    BYTE Ch = ToAnsi(CharOf(Text, i));
                    Ar.ByteOrderSerialize(&Ch, 1);
                }
            }
        } else {
            if (Ar.Ver() >= VER_ScrambledText) {
                for (i = 0; i < Text.Num(); i++) {
                    TCHAR Ch = CharOf(Text, i);
                    INT Key = Ar.Tell();
                    if (Key > 0)
                        Ch ^= Key;
                    Ar.ByteOrderSerialize(&Ch, sizeof(TCHAR));
                }
            } else {
                for (i = 0; i < Text.Num(); i++) {
                    TCHAR Ch = CharOf(Text, i);
                    Ar.ByteOrderSerialize(&Ch, sizeof(TCHAR));
                }
            }
        }
    }
    return Ar;
}

// Scaffolding for the link, not part of the unit.
void Driver_Serialize(FArchive &Ar, FString &Text)
{
    Ar << Text << (&Text)[1];
}
