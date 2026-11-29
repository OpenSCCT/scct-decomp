// versus_text_assign.cpp -- assign a character range to a narrow string
#include "versus_build.h"

extern "C" void* __cdecl memcpy(void* Dest, const void* Src, unsigned int Count);
extern "C" void* __cdecl memmove(void* Dest, const void* Src, unsigned int Count);

struct FForwardRangeTag {
};

struct FNarrowTraits {
    static char* Copy(char* Dest, const char* Src, unsigned int Count)
    {
        return Count == 0 ? Dest : (char*)memcpy(Dest, Src, Count);
    }
    static char* Move(char* Dest, const char* Src, unsigned int Count)
    {
        return Count == 0 ? Dest : (char*)memmove(Dest, Src, Count);
    }
};

class FNarrowText {
public:
    char* Start;
    char* Finish;

    unsigned int Size() const
    {
        return Finish - Start;
    }
    char* Erase(char* First, char* Last)
    {
        if (First != Last) {
            FNarrowTraits::Move(First, Last, (Finish - Last) + 1);
            char* NewFinish = Finish - (Last - First);
            Finish = NewFinish;
        }
        return First;
    }
    FNarrowText& Append(const char* First, const char* Last, const FForwardRangeTag& Tag);
    FNarrowText& AppendTagged(const char* First, const char* Last, FForwardRangeTag Tag)
    {
        return Append(First, Last, Tag);
    }
    FNarrowText& Append(const char* First, const char* Last)
    {
        return AppendTagged(First, Last, FForwardRangeTag());
    }
    FNarrowText& Assign(const char* First, const char* Last);
};

// FNarrowText::Assign
// Copies [First, Last) over the text: a range that fits overwrites the front and the rest is
// erased, a longer one overwrites what is there and the remainder is appended.
FNarrowText& FNarrowText::Assign(const char* First, const char* Last)
{
    int Count = Last - First;

    if ((unsigned int)Count <= Size()) {
        FNarrowTraits::Copy(Start, First, Count);
        Erase(Start + Count, Finish);
    } else {
        FNarrowTraits::Copy(Start, First, Size());
        Append(First + Size(), Last);
    }
    return *this;
}
