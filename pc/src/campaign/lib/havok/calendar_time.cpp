// calendar_time.cpp -- the time of day and the date, taken apart

#include "calendar_time.h"

// hkSecondsFromCalendar: the calendar holds the local time.
time_t hkSecondsFromCalendar(const hkCalendarTime* calendar)
{
    tm parts;
    parts.tm_hour = calendar->m_hour;
    parts.tm_isdst = calendar->m_isDaylightSaving;
    parts.tm_mday = calendar->m_dayOfMonth;
    parts.tm_min = calendar->m_minute;
    parts.tm_mon = calendar->m_month;
    parts.tm_sec = calendar->m_second;
    parts.tm_wday = calendar->m_dayOfWeek;
    parts.tm_yday = calendar->m_dayOfYear;
    parts.tm_year = calendar->m_year;
    return mktime(&parts);
}

// hkGetSeconds
time_t hkGetSeconds()
{
    return time(0);
}

// hkCalendarFromSeconds: gives the time at Greenwich.
hkCalendarTime hkCalendarFromSeconds(const time_t* seconds)
{
    const tm* parts = gmtime(seconds);
    hkCalendarTime calendar;
    calendar.m_hour = parts->tm_hour;
    calendar.m_isDaylightSaving = parts->tm_isdst;
    calendar.m_dayOfMonth = parts->tm_mday;
    calendar.m_minute = parts->tm_min;
    calendar.m_month = parts->tm_mon;
    calendar.m_second = parts->tm_sec;
    calendar.m_dayOfWeek = parts->tm_wday;
    calendar.m_dayOfYear = parts->tm_yday;
    calendar.m_year = parts->tm_year;
    return calendar;
}
