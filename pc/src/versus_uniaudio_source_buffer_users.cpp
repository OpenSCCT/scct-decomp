// versus_uniaudio_source_buffer_users.cpp -- a caller compiled without /GL, linked in as context
//
// Never a unit of its own. It keeps the ordinary calling convention of the byte array destructor.
#include "versus_uniaudio_subsystem.h"

void Driver_ByteArrayUsers(TArray<BYTE> *Array)
{
    Array->~TArray<BYTE>();
}
