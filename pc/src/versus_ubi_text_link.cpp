// versus_ubi_text_link.cpp -- the texts of the ubi.com client, linked in as context
//
// The body of FString::Empty follows the unit versus-fstring-empty-linked (0xf720). noinline stands
// for the callers this link does not have. Never a unit of its own.
#include "versus_build.h"
#include "versus_ubi_arrays.h"
#include "versus_ubi_client.h"

// FString::Empty
__declspec(noinline) void FString::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
}
