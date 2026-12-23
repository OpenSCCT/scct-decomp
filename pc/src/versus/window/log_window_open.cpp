// log_window_open.cpp -- the log window shows the end of the log file when it opens
#include "property_items.h"
#include "../core/file_manager.h"
#include "terminal.h"
#include "../core/containers.h"
#include "../core/array_construct.h"
#include "../core/array_destroy.h"
#include "../core/array_free.h"
#include "../core/array_add_item.h"
#include "../core/array_remove.h"

#define EM_SCROLLCARET 0x00b7
#define FILEWRITE_Append 0x08
#define FILEWRITE_AllowRead 0x10

// The link does not expand the destructor of the byte array (0x147e0) into its callers.
template<> __declspec(noinline) TArray<BYTE>::~TArray()
{
    Remove(0, ArrayNum);
}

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
                TArray<BYTE> Data(Reader->TotalSize());
                Reader->Serialize(&Data(0), Data.Num());
                delete Reader;
                INT Start = Data.Num() - 1;
                for (INT Lines = 0; Start > 0 && Lines < MaxLines; Start--)
                    Lines += Data(Start) == '\n';
                while (Start < Data.Num() && Data(Start) == '\n')
                    Start++;
                Data.AddItem('>');
                Data.AddItem(0);
                TArray<TCHAR> Text(Data.Num());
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
void Driver_ByteArrays(TArray<BYTE> *Arrays, TArray<TCHAR> *Texts)
{
    Arrays[0].~TArray();
    Arrays[1].~TArray();
}
