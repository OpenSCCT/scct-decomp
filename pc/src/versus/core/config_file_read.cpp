// config_file_read.cpp -- reading the text of a configuration file into its sections
#include "config_file_read.h"
#include "array_destroy_plain.h"

// FConfigFile::ProcessInputFileContents: reads the sections and values of a text that is in memory.
void FConfigFile::ProcessInputFileContents(FString &Contents)
{
    Empty();
    TCHAR *Ptr = (TCHAR *)*Contents;
    FConfigSection *CurrentSection = 0;
    UBOOL Done = 0;
    while (!Done) {
        while (*Ptr == '\r' || *Ptr == '\n')
            Ptr++;
        TCHAR *Start = Ptr;
        while (*Ptr && *Ptr != '\r' && *Ptr != '\n')
            Ptr++;
        if (*Ptr == 0)
            Done = 1;
        *Ptr++ = 0;
        if (*Start == '[' && Start[appStrlen(Start) - 1] == ']') {
            Start++;
            Start[appStrlen(Start) - 1] = 0;
            ExtractNumberMarker_11960(Start);
            ExtractNumberMarker_11960(Start);
            if (CurrentSection)
                CurrentSection->Shrink();
            CurrentSection = Find(Start);
            if (!CurrentSection)
                CurrentSection = &Set(Start, FConfigSection());
        } else if (CurrentSection && *Start) {
            TCHAR *Value = appStrstr(Start, L"=");
            if (Value) {
                *Value++ = 0;
                ExtractNumberMarker_11960(Start);
                ExtractNumberMarker_11960(Start);
                if (*Value == '\"' && Value[appStrlen(Value) - 1] == '\"') {
                    Value++;
                    Value[appStrlen(Value) - 1] = 0;
                }
                CurrentSection->Add(Start, Value);
            }
        }
    }
    CurrentSection->Shrink();
    Shrink();
}

// FConfigFile::Read: loads a file from disk and reads its sections and values.
void FConfigFile::Read(const TCHAR *Filename)
{
    Empty();
    FString Text;
    if (appLoadFileToString(Text, Filename, GFileManager)) {
        TCHAR *Ptr = (TCHAR *)*Text;
        FConfigSection *CurrentSection = 0;
        UBOOL Done = 0;
        while (!Done) {
            while (*Ptr == '\r' || *Ptr == '\n')
                Ptr++;
            TCHAR *Start = Ptr;
            while (*Ptr && *Ptr != '\r' && *Ptr != '\n')
                Ptr++;
            if (*Ptr == 0)
                Done = 1;
            *Ptr++ = 0;
            if (*Start == '[' && Start[appStrlen(Start) - 1] == ']') {
                Start++;
                Start[appStrlen(Start) - 1] = 0;
                ExtractNumberMarker_11960(Start);
                ExtractNumberMarker_11960(Start);
                CurrentSection = Find(Start);
                if (!CurrentSection)
                    CurrentSection = &Set(Start, FConfigSection());
            } else if (CurrentSection && *Start) {
                TCHAR *Value = appStrstr(Start, L"=");
                if (Value) {
                    *Value++ = 0;
                    ExtractNumberMarker_11960(Start);
                    ExtractNumberMarker_11960(Start);
                    if (*Value == '\"' && Value[appStrlen(Value) - 1] == '\"') {
                        Value++;
                        Value[appStrlen(Value) - 1] = 0;
                    }
                    CurrentSection->Add(Start, Value);
                }
            }
        }
    }
}

// Scaffolding for the link, not part of the units.
void Escape(void *Address);
void Driver_ConfigFileRead(FConfigFile *File, FString *Contents, const TCHAR *Filename)
{
    Escape(&GFileManager);
    Escape(&GMalloc);
    File->ProcessInputFileContents(*Contents);
    File[1].Read(Filename);
}
