// binary_reader_load.cpp -- opens the binary file of a package
#include "binary_reader.h"
#include "manager.h"

namespace magma {

// BinaryReader::Load opens a file of the package's folder and reads its start.
bool BinaryReader::Load(const String &fileName)
{
    access = GetHost()->CreateFileAccess();
    String path = directory;
    if (fileName.c_str()[0] != '\\')
        path += "\\";
    path += fileName;
    file = new File(path, access);
    if (file->Open()) {
        stream = GetObjectFactory()->CreateInputStream();
        stream->SetFile(file);
        if (!ReadHeader()) {
            Close();
            return false;
        }
        return true;
    }
    delete file;
    file = 0;
    return false;
}

} // namespace magma
