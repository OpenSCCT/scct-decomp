// file_copy.cpp -- the copy of a file that needs nothing but the functions of the file manager
#include "app_memory.h"
#include "file_manager_views.h"

// FFileManagerGeneric::Copy: copies a file in pieces of 4096 bytes and tells how far it is. Slot 6 of the table, the
// class name is that of the Versus records.
UBOOL FFileManagerGeneric::Copy(const TCHAR *Dest, const TCHAR *Src, UBOOL Replace, UBOOL EvenIfReadOnly,
                                UBOOL Attributes, FileCopyProgress Progress, INT Unused)
{
    UBOOL Success = 0;
    if (Progress)
        Progress(0.0f);
    FArchive *Reader = CreateFileReader(Src, 0, GNull);
    if (Reader) {
        INT Size = Reader->TotalSize();
        FArchive *Writer = CreateFileWriter(
            Dest, (Replace ? 0 : FILEWRITE_NoReplaceExisting) | (EvenIfReadOnly ? FILEWRITE_EvenIfReadOnly : 0), GNull);
        if (Writer) {
            BYTE Buffer[4096];
            for (INT Pos = 0; Pos < Size; Pos += sizeof(Buffer)) {
                INT Count = Min<INT>(Size - Pos, sizeof(Buffer));
                Reader->Serialize(Buffer, Count);
                if (Reader->IsError())
                    break;
                Writer->Serialize(Buffer, Count);
                if (Writer->IsError())
                    break;
                if (Progress)
                    Progress((FLOAT)Pos / Size);
            }
            Success = Writer->Close();
            delete Writer;
            if (!Success)
                Delete(Dest, 0, 0);
            Success = Success && Reader->Close();
        } else {
            Success = 0;
        }
        delete Reader;
    }
    if (Progress)
        Progress(1.0f);
    return Success;
}
