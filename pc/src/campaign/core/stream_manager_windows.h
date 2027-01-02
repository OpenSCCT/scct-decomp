// stream_manager_windows.h -- the reader that fetches pieces of an open file while the program goes on
//
// The functions stand in the class: retail has them behind the launcher's own. The name of the class is the tag of
// its memory, L"FStreamManagerWindows". The names of its functions are invented after what Windows is asked to do.
#ifndef CAMPAIGN_CORE_STREAM_MANAGER_WINDOWS_H
#define CAMPAIGN_CORE_STREAM_MANAGER_WINDOWS_H

#include "containers.h"
#include "platform_windows.h"

#define STATUS_PENDING 0x00000103

// Windows writes the state of a request to its first member.
struct OVERLAPPED {
    DWORD Internal;
    DWORD InternalHigh;
    DWORD Offset;
    DWORD OffsetHigh;
    HANDLE hEvent;
};

extern "C" __declspec(dllimport) BOOL __stdcall CancelIo(HANDLE);

// The reader as the engine knows it. The name follows that of the class for Windows.
class FStreamManager {
public:
    virtual ~FStreamManager() {}
    virtual UBOOL Open(const TCHAR *Filename) = 0;
    virtual void Close() = 0;
    virtual OVERLAPPED *Read(void *Buffer, INT Offset, INT Length) = 0;
    virtual void VirtualSlot4(INT) = 0;
    virtual void CancelAll() = 0;
    virtual void Release(OVERLAPPED *Request) = 0;
    virtual UBOOL IsDone(OVERLAPPED *Request) = 0;
    virtual FStreamManager *MakeAnother() = 0;
};

// 0x14 bytes.
class FStreamManagerWindows : public FStreamManager {
public:
    HANDLE Handle;                      // 0x04
    TArray<OVERLAPPED *> Requests;      // 0x08

    // FStreamManagerWindows::FStreamManagerWindows (0xd6c0): no file is open yet.
    FStreamManagerWindows() { Handle = INVALID_HANDLE_VALUE; }

    // FStreamManagerWindows::~FStreamManagerWindows (0xd8c0): gives up what is not read yet and closes the file.
    virtual ~FStreamManagerWindows()
    {
        Close();
    }

    virtual UBOOL Open(const TCHAR *Filename)
    {
        if (Handle != INVALID_HANDLE_VALUE)
            CloseHandle(Handle);
        Handle = CreateFileW(Filename, GENERIC_READ, FILE_SHARE_READ, 0, OPEN_EXISTING,
                             FILE_FLAG_OVERLAPPED | FILE_FLAG_NO_BUFFERING, 0);
        return Handle != INVALID_HANDLE_VALUE;
    }
    virtual void Close()
    {
        if (Handle != INVALID_HANDLE_VALUE) {
            CancelAll();
            CloseHandle(Handle);
            Handle = INVALID_HANDLE_VALUE;
        }
    }

    // FStreamManagerWindows::Read (0xd950): starts to read a piece of the file and gives the request.
    virtual OVERLAPPED *Read(void *Buffer, INT Offset, INT Length)
    {
        OVERLAPPED *Request = new(L"OVERLAPPED") OVERLAPPED;
        Request->hEvent = 0;
        Request->OffsetHigh = 0;
        Request->Offset = Offset;
        DWORD Count;
        ReadFile(Handle, Buffer, Length, &Count, (_OVERLAPPED *)Request);
        Requests.AddItem(Request);
        return Request;
    }
    virtual void VirtualSlot4(INT) {}

    // FStreamManagerWindows::CancelAll (0xd840): gives up everything that is not read yet.
    virtual void CancelAll()
    {
        if (Handle != INVALID_HANDLE_VALUE) {
            if (!CancelIo(Handle))
                GetLastError();
            for (INT i = 0; i < Requests.Num(); i++)
                delete Requests(i);
            Requests.Empty();
        }
    }

    // FStreamManagerWindows::Release (0xd780): forgets one request.
    virtual void Release(OVERLAPPED *Request)
    {
        INT Index = Requests.FindItemIndex(Request);
        if (Index != -1) {
            delete Requests(Index);
            Requests.Remove(Index);
        }
    }

    // FStreamManagerWindows::IsDone (0xd730): whether the piece of a request has been read.
    virtual UBOOL IsDone(OVERLAPPED *Request)
    {
        INT Index = Requests.FindItemIndex(Request);
        if (Index != -1 && Requests(Index)->Internal != STATUS_PENDING)
            return 1;
        return 0;
    }

    // FStreamManagerWindows::MakeAnother (0xd930): a new manager without a file.
    virtual FStreamManager *MakeAnother() { return new(L"FStreamManagerWindows") FStreamManagerWindows; }
};

#endif // CAMPAIGN_CORE_STREAM_MANAGER_WINDOWS_H
