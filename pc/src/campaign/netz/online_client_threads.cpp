// online_client_threads.cpp -- how the ubi.com client starts and stops its threads
//
// All names are invented.
#include "online_client.h"
#include "online_threads.h"

// COnlineClient::StopLoginThread: false as long as the thread still runs.
bool COnlineClient::StopLoginThread()
{
    if (GLoginThread) {
        if (!GLoginThread->IsStopping(0)) {
            GLoginThread->SignalStop();
        }
        DWORD Code = 0;
        if (GLoginThread->GetExitCode(&Code) == 0) {
            delete GLoginThread;
            GLoginThread = 0;
            PendingAction = PENDING_None;
            return true;
        }
        return false;
    }
    PendingAction = PENDING_None;
    return true;
}

// COnlineClient::StopChatThread: false as long as the thread still runs.
bool COnlineClient::StopChatThread()
{
    if (GChatThread) {
        if (!GChatThread->IsStopping(0)) {
            GChatThread->SignalStop();
        }
        DWORD Code = 0;
        if (GChatThread->GetExitCode(&Code) == 0) {
            delete GChatThread;
            GChatThread = 0;
        } else {
            return false;
        }
    }
    return true;
}

// COnlineClient::StopAddressThread: false as long as the thread still runs.
bool COnlineClient::StopAddressThread()
{
    if (GAddressThread) {
        if (!GAddressThread->IsStopping(0)) {
            GAddressThread->SignalStop();
        }
        DWORD Code = 0;
        if (GAddressThread->GetExitCode(&Code) == 0) {
            delete GAddressThread;
            GAddressThread = 0;
        } else {
            return false;
        }
    }
    return true;
}

// COnlineClient::StartLoginThread: false when there is no memory for it.
bool COnlineClient::StartLoginThread()
{
    GLoginThread = new FOnlineLoginThread;
    if (GLoginThread) {
        GLoginThread->Create(false, 0);
        return true;
    }
    return false;
}

// COnlineClient::StartChatThread: false when there is no memory for it.
bool COnlineClient::StartChatThread()
{
    GChatThread = new FOnlineChatThread;
    if (GChatThread) {
        GChatThread->Create(false, 0);
        return true;
    }
    return false;
}

// COnlineClient::StartAddressThread: false when there is no memory for it.
bool COnlineClient::StartAddressThread()
{
    GAddressThread = new FOnlineAddressThread;
    if (GAddressThread) {
        GAddressThread->Create(false, 0);
        return true;
    }
    return false;
}
