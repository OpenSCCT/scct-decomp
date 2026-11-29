// versus_unnamed_sound_buffer_20ad90.cpp -- creation of an 8 kHz mono DirectSound buffer
#include "versus_build.h"
#include "versus_unnamed_sound_buffer_20ad90.h"

// FUnnamedSoundBuffer_20ad90::CreateBuffer
// Releases the buffer it holds and creates a 16-bit mono 8000 Hz one. Returns 0, or -1 when
// DirectSound refuses.
INT FUnnamedSoundBuffer_20ad90::CreateBuffer()
{
    WAVEFORMATEX wfx;
    DSBUFFERDESC dsbd;

    if (unk_4)
        unk_4->Release();
    unk_4 = 0;
    wfx.wFormatTag = 1;
    wfx.nChannels = 1;
    wfx.nSamplesPerSec = 8000;
    wfx.wBitsPerSample = 16;
    wfx.nBlockAlign = wfx.wBitsPerSample / 8 * wfx.nChannels;
    wfx.nAvgBytesPerSec = wfx.nBlockAlign * wfx.nSamplesPerSec;
    wfx.cbSize = 0;
    unk_14 = 0x140;
    unk_14 -= unk_14 % wfx.nBlockAlign;
    unk_8 = unk_14 * 5;
    memset(&dsbd, 0, sizeof(dsbd));
    dsbd.dwSize = sizeof(dsbd);
    dsbd.dwFlags = 0x88;
    dsbd.dwBufferBytes = unk_8;
    dsbd.guid3DAlgorithm = GUID_NULL;
    dsbd.lpwfxFormat = &wfx;
    if (unk_0->unk_24->CreateSoundBuffer(&dsbd, &unk_4, 0) < 0) {
        UnnamedDebugHook_2087a0(0);
        return -1;
    }
    return 0;
}
