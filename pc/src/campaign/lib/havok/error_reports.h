// error_reports.h -- messages that other parts of the library report through one call
//
// The names in this file are invented.
#ifndef CAMPAIGN_LIB_HAVOK_ERROR_REPORTS_H
#define CAMPAIGN_LIB_HAVOK_ERROR_REPORTS_H

class hkCountedObject;

void hkReportReferenceCount(const hkCountedObject* object, const char* place);
void hkReportError(const char* text);

#endif // CAMPAIGN_LIB_HAVOK_ERROR_REPORTS_H
