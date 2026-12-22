// versus_mgm_read_file.cpp -- opens a menu file's document and ends its reader

#include "versus_mgm_heap.h"
#include "versus_mgm_file_reader.h"

// MgmFileReader::~MgmFileReader
MgmFileReader::~MgmFileReader()
{
}

// MgmFileReader::Load
bool MgmFileReader::Load(const char *Name)
{
    MgmStream &Stream = *GetMgmHost()->CreateStream();
    MagmaString Path(Directory);
    if (*Name != '\\')
        Path += "\\";
    Path += Name;
    if (!Stream.Open(Path.c_str()))
        return false;
    INT Size = Stream.GetSize();
    char *Buffer = (char *)MagmaMalloc(Size + 1, 0);
    if (!Buffer) {
        Stream.Close();
        return false;
    }
    Stream.Read(Buffer, Size);
    Stream.Close();
    delete &Stream;
    Buffer[Size] = '\0';
    bool bParsed = Document.SetDoc(Buffer);
    MagmaFree(Buffer);
    return bParsed;
}
