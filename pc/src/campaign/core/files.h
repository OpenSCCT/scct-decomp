// files.h -- whole files in memory, and the names of files that the engine makes up
#ifndef CAMPAIGN_CORE_FILES_H
#define CAMPAIGN_CORE_FILES_H

#include "containers.h"
#include "file_manager.h"

UBOOL appLoadFileToArray(TArray<BYTE> &Result, const TCHAR *Filename, FFileManager *FileManager = GFileManager);
UBOOL appSaveArrayToFile(const TArray<BYTE> &Array, const TCHAR *Filename, FFileManager *FileManager = GFileManager);
UBOOL appIsFileWritable(const TCHAR *Filename);                     // 0x3cc710, name invented
const TCHAR *GetDefaultUserIni();                                   // 0x3cc740, name invented
void appCreateTempFilename(const TCHAR *Path, TCHAR *Result);       // 0x3cc7b0

#endif // CAMPAIGN_CORE_FILES_H
