// error_reports.cpp -- messages that other parts of the library report through one call
//
// The file ".\\error\\hkError.cpp" is named in the calls. The names of the functions are invented.
#include "error_reports.h"
#include "hk_error.h"

void hkReportReferenceCount(const hkCountedObject* object, const char* place)
{
    char buffer[512];
    hkOutStream stream(buffer, sizeof(buffer), true);
    stream << "Reference count error on object " << (const void*)object << " with ref count of"
           << (int)object->m_referenceCount
           << " in " << place << ".\n"
           << " * Are calling delete instead of removeReference?\n"
           << " * Have you called removeReference too many times?\n"
           << " * Is this a valid object?"
           << " * Do you have more than 32768 references? (unlikely)\n";
    hkErrorFilter::getInstance()->message("Error", 0x2c66f2d8, buffer, ".\\error\\hkError.cpp", 20);
}

void hkReportError(const char* text)
{
    char buffer[512];
    hkOutStream stream(buffer, sizeof(buffer), true);
    stream << text;
    hkErrorFilter::getInstance()->message("Error", 0x2636fe25, buffer, ".\\error\\hkError.cpp", 27);
}
