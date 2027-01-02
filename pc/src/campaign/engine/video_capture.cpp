// video_capture.cpp -- writes what the engine draws into an AVI file
//
// "AVICapture" is the tag of the picture's memory. The names of the functions and of the globals are invented. The
// imported functions are those of the library Video for Windows.
#include "../core/app_memory.h"
#include "../core/app_strings.h"
#include "../core/memory_allocator.h"
#include "../level/level.h"
#include "../render/render_device.h"
#include "engine.h"
#include "viewport.h"

#pragma pack(push, 8)

// The part of the Video for Windows interface that the capture uses.
struct IAVIFile;
struct IAVIStream;

struct AVISTREAMINFOW {
    DWORD fccType;
    DWORD fccHandler;
    DWORD dwFlags;
    DWORD dwCaps;
    _WORD wPriority;
    _WORD wLanguage;
    DWORD dwScale;
    DWORD dwRate;
    DWORD dwStart;
    DWORD dwLength;
    DWORD dwInitialFrames;
    DWORD dwSuggestedBufferSize;
    DWORD dwQuality;
    DWORD dwSampleSize;
    INT   rcFrame[4];
    DWORD dwEditCount;
    DWORD dwFormatChangeCount;
    TCHAR szName[64];
};

struct AVICOMPRESSOPTIONS {
    DWORD fccType;
    DWORD fccHandler;
    DWORD dwKeyFrameEvery;
    DWORD dwQuality;
    DWORD dwBytesPerSecond;
    DWORD dwFlags;
    void *lpFormat;
    DWORD cbFormat;
    void *lpParms;
    DWORD cbParms;
    DWORD dwInterleaveEvery;
};

struct BITMAPINFOHEADER {
    DWORD biSize;
    INT   biWidth;
    INT   biHeight;
    _WORD biPlanes;
    _WORD biBitCount;
    DWORD biCompression;
    DWORD biSizeImage;
    INT   biXPelsPerMeter;
    INT   biYPelsPerMeter;
    DWORD biClrUsed;
    DWORD biClrImportant;
};

#pragma pack(pop)

extern "C" {
void __stdcall AVIFileInit();
long __stdcall AVIFileOpenW(IAVIFile **File, const TCHAR *Name, DWORD Mode, void *Handler);
long __stdcall AVIFileCreateStreamW(IAVIFile *File, IAVIStream **Stream, AVISTREAMINFOW *Info);
int __stdcall AVISaveOptions(void *Window, DWORD Flags, INT StreamCount, IAVIStream **Streams,
                             AVICOMPRESSOPTIONS **Options);
long __stdcall AVIMakeCompressedStream(IAVIStream **Compressed, IAVIStream *Source, AVICOMPRESSOPTIONS *Options,
                                       void *Handler);
long __stdcall AVIStreamSetFormat(IAVIStream *Stream, INT Position, void *Format, INT Size);
}

extern INT                GCaptureHeight;       // 0x111fa528
extern INT                GCaptureSize;         // 0x111fa52c, bytes of a picture
extern BITMAPINFOHEADER   GCaptureFormat;       // 0x111fa530
extern AVISTREAMINFOW     GCaptureInfo;         // 0x111fa558
extern INT                GCapturePitch;        // 0x111fa624, bytes of a line
extern INT                GCaptureFrame;        // 0x111fa628
extern UBOOL              GIsWritingVideo;      // 0x111fa62c
extern INT                GCaptureWidth;        // 0x111fa630
extern BYTE              *GCapturePixels;       // 0x111fa63c
extern IAVIFile          *GCaptureFile;         // 0x111fa640
extern IAVIStream        *GCaptureStream;       // 0x111fa644
extern IAVIStream        *GCaptureCompressed;   // 0x111fa648
extern UViewport         *GCaptureViewport;     // 0x111fa650
extern UBOOL              GFixedFrameTime;      // 0x112327d8
extern FLOAT              GFixedFrameSeconds;   // 0x111c8b5c

void StopVideo();                               // 0x175120

// StartVideo: opens an AVI file, asks for a compressor and sets the engine to a fixed time for every frame. The width
// of the window has to be a multiple of four.
void StartVideo(const TCHAR *FileName, ULevel *Level, INT FramesPerSecond, UViewport *Viewport)
{
    AVIFileInit();
    if (AVIFileOpenW(&GCaptureFile, FileName, 0x1001, 0) != 0) {
        StopVideo();
        return;
    }
    GCaptureViewport = Viewport;
    GCaptureHeight = Viewport->SizeY;
    GCaptureWidth = Viewport->SizeX;
    if ((INT)((GCaptureWidth + 3U) / 4 * 4) - GCaptureWidth != 0) {
        StopVideo();
        return;
    }
    GCapturePitch = GCaptureWidth * 4;
    GCaptureSize = GCapturePitch * GCaptureHeight;
    GCapturePixels = (BYTE *)GMalloc->Malloc(GCaptureSize, L"AVICapture");

    GCaptureInfo.fccType = 0x73646976;          // vids
    GCaptureInfo.fccHandler = 0x4356534d;       // MSVC
    GCaptureInfo.dwFlags = 0;
    GCaptureInfo.dwCaps = 0;
    GCaptureInfo.wPriority = 1;
    GCaptureInfo.wLanguage = 0;
    GCaptureInfo.dwScale = 1;
    GCaptureInfo.dwRate = FramesPerSecond;
    GCaptureInfo.dwStart = 0;
    GCaptureInfo.dwLength = 0;
    GCaptureInfo.dwInitialFrames = 0;
    GCaptureInfo.dwSuggestedBufferSize = GCaptureSize;
    GCaptureInfo.dwQuality = 0xffffffff;
    GCaptureInfo.dwSampleSize = 0;
    GCaptureInfo.rcFrame[0] = 0;
    GCaptureInfo.rcFrame[1] = 0;
    GCaptureInfo.rcFrame[2] = GCaptureWidth;
    GCaptureInfo.rcFrame[3] = GCaptureHeight;
    GCaptureInfo.dwEditCount = 0;
    GCaptureInfo.dwFormatChangeCount = 0;
    appStrcpy(GCaptureInfo.szName, L"Splinter Cell Video");
    if (AVIFileCreateStreamW(GCaptureFile, &GCaptureStream, &GCaptureInfo) != 0) {
        StopVideo();
        return;
    }

    AVICOMPRESSOPTIONS Options;
    AVICOMPRESSOPTIONS *OptionList[1] = { &Options };
    appMemset(&Options, 0, sizeof(Options));
    if (!AVISaveOptions(0, 0, 1, &GCaptureStream, OptionList)) {
        StopVideo();
        return;
    }
    if (AVIMakeCompressedStream(&GCaptureCompressed, GCaptureStream, &Options, 0) != 0) {
        StopVideo();
        return;
    }

    GCaptureFormat.biSize = sizeof(GCaptureFormat);
    GCaptureFormat.biWidth = GCaptureWidth;
    GCaptureFormat.biHeight = GCaptureHeight;
    GCaptureFormat.biPlanes = 1;
    GCaptureFormat.biBitCount = 32;
    GCaptureFormat.biCompression = 0;
    GCaptureFormat.biSizeImage = 0;
    GCaptureFormat.biXPelsPerMeter = 1000;
    GCaptureFormat.biYPelsPerMeter = 1000;
    GCaptureFormat.biClrUsed = 0;
    GCaptureFormat.biClrImportant = 0;
    if (AVIStreamSetFormat(GCaptureCompressed, 0, &GCaptureFormat, sizeof(GCaptureFormat)) != 0) {
        StopVideo();
        return;
    }

    GCaptureFrame = 0;
    GIsWritingVideo = 1;
    if (!Level->unk_84[9] && !Level->unk_84[13]) {
        GFixedFrameTime = 1;
        GFixedFrameSeconds = 1.f / FramesPerSecond;
    }
}
