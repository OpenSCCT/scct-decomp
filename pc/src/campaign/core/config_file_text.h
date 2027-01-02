// config_file_text.h -- FConfigFile::Read: how an .ini file is taken apart
#ifndef CAMPAIGN_CORE_CONFIG_FILE_TEXT_H
#define CAMPAIGN_CORE_CONFIG_FILE_TEXT_H

#include "config_cache_ini.h"

UBOOL appLoadFileToString(FString &Result, const TCHAR *Filename, FFileManager *FileManager = GFileManager);

// Takes the sections from a file. The text is cut up where it lies. The name is that of Versus.
inline void FConfigFile::Read(const TCHAR *Filename, FFileManager *FileManager)
{
    Empty();
    FString Text;
    if (appLoadFileToString(Text, Filename, FileManager)) {
        TCHAR *Ptr = (TCHAR *)*Text;
        FConfigSection *CurrentSection = 0;
        UBOOL bDone = 0;
        while (!bDone) {
            while (*Ptr == '\r' || *Ptr == '\n')
                Ptr++;
            TCHAR *Start = Ptr;
            while (*Ptr && *Ptr != '\r' && *Ptr != '\n')
                Ptr++;
            if (*Ptr == 0)
                bDone = 1;
            *Ptr++ = 0;
            if (*Start == '[' && Start[appStrlen(Start) - 1] == ']') {
                Start++;
                Start[appStrlen(Start) - 1] = 0;
                CurrentSection = Find(Start);
                if (!CurrentSection)
                    CurrentSection = &Set(Start, FConfigSection());
            } else if (CurrentSection && *Start) {
                TCHAR *Value = (TCHAR *)appStrstr(Start, L"=");
                if (Value) {
                    *Value++ = 0;
                    if (*Value == '"' && Value[appStrlen(Value) - 1] == '"') {
                        Value++;
                        Value[appStrlen(Value) - 1] = 0;
                    }
                    CurrentSection->Add(Start, Value);
                }
            }
        }
    }
}

#endif // CAMPAIGN_CORE_CONFIG_FILE_TEXT_H
