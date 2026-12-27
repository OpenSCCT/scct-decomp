// calendar_time.h -- the time of day and the date, taken apart
//
// All names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_CALENDAR_TIME_H
#define CAMPAIGN_LIB_HAVOK_CALENDAR_TIME_H

#include <time.h>

// The members count as those of the C library's tm do.
struct hkCalendarTime {
    int m_second;
    int m_minute;
    int m_hour;
    int m_dayOfMonth;
    int m_month;
    int m_year;
    int m_dayOfWeek;
    int m_dayOfYear;
    int m_isDaylightSaving;
};

time_t __cdecl hkSecondsFromCalendar(const hkCalendarTime* calendar);
time_t __cdecl hkGetSeconds();
hkCalendarTime __cdecl hkCalendarFromSeconds(const time_t* seconds);

#endif // CAMPAIGN_LIB_HAVOK_CALENDAR_TIME_H
