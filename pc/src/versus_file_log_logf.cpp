// versus_file_log_logf.cpp -- FileLog.Logf, the script native that writes a line to the log file
#include "versus_build.h"
#include "versus_file_log.h"

// AFileLog::execLogf
// Writes the string and a line end to the log file as single-byte text.
void AFileLog::execLogf(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(S);
    P_FINISH;
    ANSICHAR Line[1024];
    FString Text = S + L"\r\n";
    INT i;
    for (i = 0; i < Text.Len(); i++)
        Line[i] = ToAnsi((*Text)[i]);
    Line[i] = 0;
    LogAr->Serialize(Line, i);
}

// AFileLog::execCloseLog
void AFileLog::execCloseLog(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (LogAr)
        delete LogAr;
    LogAr = 0;
}
