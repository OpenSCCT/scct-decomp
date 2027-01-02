// file_system.cpp -- the files and the console behind the streams
//
// All names in this file are invented.
#include <stdio.h>
#include "files.h"

extern "C" __declspec(dllimport) void __stdcall OutputDebugStringA(const char* text);

// Writes to the console and to the debugger (table at 0x11149878).
class hkConsoleWriter : public hkStreamWriter {
public:
    virtual hkBool isGood();
    virtual int write(const void* data, int numBytes);
};

hkConsoleErrorHandler::hkConsoleErrorHandler()
    : m_output(hkFileSystem::getInstance()->openConsole(hkFileSystem::OUTPUT)),
      m_errors(hkFileSystem::getInstance()->openConsole(hkFileSystem::ERRORS))
{
    m_output.m_writer->removeReference();
    m_errors.m_writer->removeReference();
}

hkOutStream* hkConsoleErrorHandler::getStream()
{
    return &m_output;
}

hkOutStream* hkConsoleErrorHandler::getErrorStream()
{
    return &m_errors;
}

hkStreamWriter* hkStdFileSystem::openConsole(int console)
{
    return new hkConsoleWriter;
}

hkBool hkConsoleWriter::isGood()
{
    return true;
}

// Files that cannot tell their place are read through a buffer.
hkStreamReader* hkStdFileSystem::openReader(const char* fileName)
{
    hkStreamReader* file = new hkFileReader(fileName);
    if (!file->canMark()) {
        hkStreamReader* reader = new hkBufferedReader(file, 4096);
        file->removeReference();
        return reader;
    }
    return file;
}

hkStreamWriter* hkStdFileSystem::openWriter(const char* fileName)
{
    hkStreamWriter* file = new hkFileWriter(fileName);
    hkStreamWriter* writer = new hkBufferedWriter(file, 4096);
    file->removeReference();
    return writer;
}

// A text without a 0 at its end is copied first.
int hkConsoleWriter::write(const void* data, int numBytes)
{
    const char* text = static_cast<const char*>(data);
    if (numBytes != 0) {
        if (text[numBytes - 1] == 0) {
            OutputDebugStringA(text);
            ::printf("%s", text);
        } else {
            hkArray<char> copy(numBytes + 1);
            hkArray<char>::copy(copy.begin(), text, numBytes);
            copy[numBytes] = 0;
            OutputDebugStringA(copy.begin());
            ::printf("%s", copy.begin());
        }
    }
    return numBytes;
}
