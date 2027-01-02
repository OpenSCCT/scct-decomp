// online_client_log.cpp -- two helpers of the online client
//
// The names are invented.
#include "online_client.h"
#include <stdarg.h>
#include <stdio.h>

// WaitMilliseconds: lets the thread rest.
void WaitMilliseconds(INT Milliseconds)
{
    appSleep(Milliseconds * 0.001f);
}

// COnlineClient::Log: formats a line. The released game does nothing with it.
void COnlineClient::Log(const char *Format, ...)
{
    char Text[0x400];
    va_list Arguments;
    va_start(Arguments, Format);
    vsprintf(Text, Format, Arguments);
    va_end(Arguments);
}
