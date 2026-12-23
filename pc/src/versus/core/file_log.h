// file_log.h -- Engine.FileLog, an actor that writes lines of text to a log file
#ifndef VERSUS_CORE_FILE_LOG_H
#define VERSUS_CORE_FILE_LOG_H

#include "../../unreal_types.h"

// The Versus array and string classes. FString is declared here with the concatenation
// operator FileLog.Logf calls, which core/arrays.h does not declare yet; the shared
// headers skip their own copy once VERSUS_ARRAYS_H is defined.
#ifndef VERSUS_ARRAYS_H
#define VERSUS_ARRAYS_H

class FArray {
public:
    void *Data;
    INT   ArrayNum;
    INT   ArrayMax;

    FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    void Insert(INT Index, INT Count, INT ElementSize);
    void Remove(INT Index, INT Count, INT ElementSize);
};

template<class T> class TArray : public FArray {
public:
    ~TArray();
};

// A dynamic string: an array of TCHAR that includes the terminating zero.
class FString : public TArray<TCHAR> {
public:
    const TCHAR *operator*() const { return ArrayNum ? (const TCHAR *)Data : L""; }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    FString() {}
    ~FString();
    FString operator+(const TCHAR *Str);
};

#endif // VERSUS_ARRAYS_H

#include "../actor/actor.h"
#include "../script/script_frame.h"
#include "archive_bytes.h"
#include "../actor/info.h"

// The character as one byte; a character that does not fit becomes DEL.
inline ANSICHAR ToAnsi(TCHAR Ch)
{
    return Ch < 0x100 ? Ch : 0x7f;
}

// Engine.FileLog
class AFileLog : public AInfo {
public:
    FArchive *LogAr;            // the open log file; the name is invented

    void execLogf(FFrame &Stack, RESULT_DECL);
    void execCloseLog(FFrame &Stack, RESULT_DECL);
};

#endif // VERSUS_FILE_LOG_H
