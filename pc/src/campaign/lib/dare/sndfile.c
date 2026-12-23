/* sndfile.c -- functions at file offsets 0x7945b0 to 0x794740. */

#include "sndfile.h"
#include "sound_win32.h"
#include "snderr.h"

/* Reads, writes and measures a file (sndfile.c) */

/* SND_fn_ulReadFileSnd: the number of bytes read, 0 on failure */
unsigned long __stdcall SND_fn_ulReadFileSnd(SndFile hFile, unsigned long ulNbBytes, void *pvBuffer)
{
    unsigned long read = 0;
    if (!ReadFile(hFile, pvBuffer, ulNbBytes, &read, 0)) {
        GetLastError();
        return 0;
    }
    return read;
}

/* SND_fn_ulWriteFileSnd: the number of bytes written, 0 on failure */
unsigned long __stdcall SND_fn_ulWriteFileSnd(SndFile hFile, unsigned long ulNbBytes,
                                              const void *pvBuffer)
{
    unsigned long written = 0;
    if (!WriteFile(hFile, pvBuffer, ulNbBytes, &written, 0)) {
        GetLastError();
        return 0;
    }
    return written;
}

/* SND_fn_ulGetFileSize */
unsigned long __stdcall SND_fn_ulGetFileSize(SndFile hFile)
{
    return GetFileSize(hFile, 0);
}

/* Moves a file's read position (sndfile.c) */

/* SND_fn_ulSeekFileSnd: origin 0, 1 or 2 counts from the start, the current position or the
   end; returns the new position, or -1 on failure. Any other origin is reported and then
   counts from the start. */
unsigned long __stdcall SND_fn_ulSeekFileSnd(SndFile hFile, long lOffset, int origin)
{
    unsigned long method;
    unsigned long result;
    switch (origin) {
    default:
        SND_fn_vDisplayError(E_uwSndErrorReadingFile, "Bad _eOrigin parameter for SND_fn_lSeekFileSnd.");
        /* fall through */
    case 0:
        method = FILE_BEGIN;
        break;
    case 1:
        method = FILE_CURRENT;
        break;
    case 2:
        method = FILE_END;
        break;
    }
    result = SetFilePointer(hFile, lOffset, 0, method);
    if (result == INVALID_SET_FILE_POINTER || result == ERROR_NEGATIVE_SEEK)
        return INVALID_SET_FILE_POINTER;
    return result;
}
