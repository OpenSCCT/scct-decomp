// versus_log_window_open.cpp -- the log window shows the end of the log file when it opens
//
// The code is that of versus_log_window_show.cpp, which has the function's own record. Here the
// arrays are one template with real destructors, which the exception clean-up calls.
#include "versus_property_items.h"

#define EM_SCROLLCARET 0x00b7
#define FILEWRITE_Append 0x08
#define FILEWRITE_AllowRead 0x10

extern const TCHAR FArray_ProtectedCstorTag[];     // L"Farray::protectedcstor"

class FFileManager {
public:
    virtual void Virtual00() = 0;
    virtual void Virtual01() = 0;
    virtual FArchive *CreateFileReader(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
    virtual FArchive *CreateFileWriter(const TCHAR *Filename, DWORD Flags = 0,
        FOutputDevice *Error = GNull, DWORD Unknown = 0) = 0;
};
extern FFileManager *GFileManager;

// FAKEMATCH: the original is FArray, whose shared header lacks the constructor with a count.
class FCountedArray {
public:
    void *Data;
    INT ArrayNum;
    INT ArrayMax;

    FCountedArray(INT InNum, INT ElementSize) : ArrayNum(InNum), ArrayMax(InNum)
    {
        if (!ArrayMax)
            Data = 0;
        else
            Data = GMalloc->Malloc(ArrayMax * ElementSize, FArray_ProtectedCstorTag);
    }
    INT Num() const { return ArrayNum; }
    INT Add(INT Count, INT ElementSize) { return ((FArray *)this)->Add(Count, ElementSize); }
    void Remove(INT Index, INT Count, INT ElementSize)
    {
        ((FArray *)this)->Remove(Index, Count, ElementSize);
    }
};

// FAKEMATCH: FArray again, with its destructor.
class FFreedArray : public FCountedArray {
public:
    FFreedArray(INT InNum, INT ElementSize) : FCountedArray(InNum, ElementSize) {}
    ~FFreedArray()
    {
        if (Data)
            GMalloc->Free(Data);
    }
};

// FAKEMATCH: the original is TArray, whose shared header lacks the constructor with a count.
template<class T> class TCountedArray : public FFreedArray {
public:
    TCountedArray(INT InNum) : FFreedArray(InNum, sizeof(T)) {}
    ~TCountedArray() { Remove(0, ArrayNum, sizeof(T)); }
    T &operator()(INT Index) { return static_cast<T *>(Data)[Index]; }
    INT AddItem(T Item)
    {
        INT Index = Add(1, sizeof(T));
        (*this)(Index) = Item;
        return Index;
    }
};

// The link does not expand the destructor of the byte array (0x147e0) into its callers.
template<> __declspec(noinline) TCountedArray<BYTE>::~TCountedArray()
{
    Remove(0, ArrayNum, sizeof(BYTE));
}

// A window whose last line takes commands. The names of the members are ours.
class WTerminal : public WWindow, public FOutputDevice {
public:
    WEdit Display;
    INT unk_98;
    void *Exec;
    INT MaxLines;
    INT SlackLines;
    TCHAR Typing[256];
    UBOOL Shown;
};

// The log window.
class WLog : public WTerminal {
public:
    UINT NotifyMessage;
    FArchive *&LogAr;
    FString LogFilename;

    virtual void VirtualSlot27(UBOOL bShow);
};

// WLog::VirtualSlot27: closes the log file, puts its last lines in the window and opens it again to
// write on.
void WLog::VirtualSlot27(UBOOL bShow)
{
    Shown = bShow;
    if (bShow) {
        if (LogAr) {
            delete LogAr;
            FArchive *Reader = GFileManager->CreateFileReader(*LogFilename);
            if (Reader) {
                TCountedArray<BYTE> Data(Reader->TotalSize());
                Reader->Serialize(&Data(0), Data.Num());
                delete Reader;
                INT Start = Data.Num() - 1;
                for (INT Lines = 0; Start > 0 && Lines < MaxLines; Start--)
                    Lines += Data(Start) == '\n';
                while (Start < Data.Num() && Data(Start) == '\n')
                    Start++;
                Data.AddItem('>');
                Data.AddItem(0);
                TCountedArray<TCHAR> Text(Data.Num());
                for (INT i = 0; i < Data.Num(); i++)
                    Text(i) = Data(i);
                Display.SetText(&Text(Start));
            }
            LogAr = GFileManager->CreateFileWriter(*LogFilename,
                FILEWRITE_Append | FILEWRITE_AllowRead);
        }
        INT Length = Display.GetLength();
        Display.SetSelection(Length, Length);
        SendMessageX(Display, EM_SCROLLCARET, 0, 0);
    }
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_LogWindowShow(WLog *Window)
{
    Escape(&GMalloc);
    Window->WLog::VirtualSlot27(1);
}
void Driver_ByteArrays(TCountedArray<BYTE> *Arrays, TCountedArray<TCHAR> *Texts)
{
    Arrays[0].~TCountedArray();
    Arrays[1].~TCountedArray();
}
