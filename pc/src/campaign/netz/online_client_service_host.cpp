// online_client_service_host.cpp -- where the ubi.com client asks for its servers
//
// The names of the settings are those of the configuration file. All others are invented.
#include "online_client.h"
#include "../core/config_cache.h"

extern FConfigCache *GConfig;

extern "C" int __cdecl _wtoi(const TCHAR *Text);

// The host that is asked when the configuration names none.
extern const char *GOnlineServiceHost;                          // 0x110dc780

// COnlineClient::ReadServiceHost: takes the host and the HTTP proxy from the configuration.
bool COnlineClient::ReadServiceHost()
{
    TCHAR Text[0x100];
    TCHAR Port[10];
    if (!GConfig->GetString(L"UBI.COM", L"Discovery", Text, 0xff)) {
        strncpy(ServiceHost, GOnlineServiceHost, 0xff);
        ServiceHost[0xfe] = 0;
        CopyAnsiToUnicode(Text, GOnlineServiceHost);
        GConfig->SetString(L"UBI.COM", L"Discovery", Text);
    } else {
        CopyUnicodeToAnsi(ServiceHost, Text);
    }

    memset(Text, 0, 0xff * sizeof(TCHAR));
    if (GConfig->GetString(L"UBI.COM", L"ProxyAddress", Text, 0xff)
        && GConfig->GetString(L"UBI.COM", L"ProxyPort", Port, 10) && appStrlen(Text) > 1
        && appStrlen(Port) > 1) {
        bProxy = true;
        CopyUnicodeToAnsi(ProxyHost, Text);
        ProxyPort = _wtoi(Port);
        return true;
    }
    bProxy = false;
    GConfig->SetString(L"UBI.COM", L"ProxyAddress", L"");
    GConfig->SetString(L"UBI.COM", L"ProxyPort", L"");
    return true;
}
