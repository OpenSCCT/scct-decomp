// Work item 0077 (LTCG retry): appSaveStringToFile (Versus RVA 0x12cf0), UnMisc.cpp.
// Retail built this unit with /GL and linked with /LTCG: String arrives in EDI,
// FileManager in ECX, Filename on the stack.

#include "../build.h"
#include "../../unreal_types.h"
#include "memory_allocator.h"
#include "archive.h"
#include "../classes/object_globals.h"
#include "file_manager.h"
#include "containers.h"
#include "array_construct.h"
#include "array_free.h"

typedef unsigned short UNICHAR;
#define UNICODE_BOM 0xfeff

class FOutputDevice;

template <class T> __declspec(noinline) TArray<T>::~TArray()
{
    FArray::Remove(0, ArrayNum, sizeof(T));
}

inline ANSICHAR ToAnsi(TCHAR In) { return (_WORD)In < 0x100 ? In : 0x7f; }
inline TCHAR FromAnsi(ANSICHAR In) { return (BYTE)In; }

// Neutral name: a global flag that forces the byte-order-marked UTF-16 save path.

UBOOL appSaveStringToFile(const FString &String, const TCHAR *Filename, FFileManager *FileManager)
{
    if (!String.Len())
        return 0;
    FArchive *Ar = FileManager->CreateFileWriter(Filename);
    if (!Ar)
        return 0;
    UBOOL SaveAsUnicode = 0;
    if (GForceUnicodeSave)
    {
        UNICHAR BOM = UNICODE_BOM;
        Ar->Serialize(&BOM, sizeof(BOM));
        SaveAsUnicode = 1;
    }
    else
    {
        for (INT i = 0; i < String.Len(); i++)
        {
            if ((*String)[i] != FromAnsi(ToAnsi((*String)[i])))
            {
                UNICHAR BOM = UNICODE_BOM;
                Ar->Serialize(&BOM, sizeof(BOM));
                SaveAsUnicode = 1;
                break;
            }
        }
    }
    if (!SaveAsUnicode)
    {
        TArray<ANSICHAR> AnsiBuffer(String.Len());
        for (INT i = 0; i < String.Len(); i++)
            AnsiBuffer(i) = ToAnsi((*String)[i]);
        Ar->Serialize(&AnsiBuffer(0), String.Len());
    }
    else
    {
        Ar->Serialize((void *)*String, String.Len() * sizeof(TCHAR));
    }
    delete Ar;
    return 1;
}

// Scaffolding for the link, not part of the unit.
void Escape(void *);
void Driver_12cf0(const FString *S, const TCHAR *F, FFileManager *M)
{
    Escape(&GMalloc); Escape(&GForceUnicodeSave); Escape(&GNull);
    Escape((void *)appSaveStringToFile(*S, F, M));
}
