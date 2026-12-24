// time_zone_text.cpp -- the local time zone as text

#include <time.h>
#include "app_strings.h"
#include "app_text.h"
#include "containers.h"

// GetTimeZoneText: the hours between local time and Greenwich, with a sign. The name is invented.
FString GetTimeZoneText()
{
    TCHAR *Text = appStaticString1024();
    time_t Now;
    time(&Now);
    FLOAT Hours = (INT)(Now - mktime(gmtime(&Now))) / 3600;
    appSprintf(Text, Hours > 0.0f ? L"+%1.1f" : L"%1.1f", Hours);
    return FString(Text);
}
