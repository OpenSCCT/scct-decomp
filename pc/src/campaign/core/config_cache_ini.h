// config_cache_ini.h -- the settings in the .ini files: sections, files and the cache of all files
//
// The layouts are those the functions at 0x21ec0-0x24660 show. The names are those of Versus, where FConfigCacheIni
// stands in the executable and the others were taken over from the functions' roles.
#ifndef CAMPAIGN_CORE_CONFIG_CACHE_INI_H
#define CAMPAIGN_CORE_CONFIG_CACHE_INI_H

#include "app_text.h"
#include "config_cache.h"
#include "config_maps.h"
#include "file_manager.h"

extern FFileManager *GSecondFileManager;                // 0x111c88a8, name invented

void appGetWindowsProfileFolder(TCHAR *Path);           // 0x3d2320, name invented

// The values of one section by their keys
class FConfigSection : public TMap<FString, FString> {
public:
    FConfigSection() {}
};

// The sections of one file by their names
class FConfigFile : public TMap<FString, FConfigSection> {
public:
    UBOOL Dirty;                // 0x14, it differs from the file
    UBOOL NoSave;               // 0x18

    // Starts without sections
    FConfigFile() : Dirty(0), NoSave(0) {}
    void Read(const TCHAR *Filename, FFileManager *FileManager);        // 0x231f0
    UBOOL Write(const TCHAR *Filename);                                 // 0x22820
};

// FAKEMATCH: TMap<FString, FConfigSection>, for the second of three equal places in FConfigCacheIni::Find. Retail calls
// the constructor of the map there and expands it at the first place. This compiler expands both.
class FConfigSectionsCalled : public TMapBase<FString, FConfigSection> {
public:
    FConfigSectionsCalled();                                            // 0x23a90
};

// FAKEMATCH: FConfigFile, with FConfigSectionsCalled as its base
class FConfigFileCalled : public FConfigSectionsCalled {
public:
    UBOOL Dirty;                // 0x14
    UBOOL NoSave;               // 0x18

    FConfigFileCalled() : Dirty(0), NoSave(0) {}
};

// All files by their names
class FConfigCacheIni : public FConfigCache, public TMap<FString, FConfigFile> {
public:
    FString SystemIni;          // 0x18
    FString UserIni;            // 0x24

    // Starts without files
    FConfigCacheIni() {}

    // Gives the value of a key in a text buffer that is used again after a while
    virtual const TCHAR *GetStr(const TCHAR *Section, const TCHAR *Key, const TCHAR *Filename)
    {
        TCHAR *Result = appStaticString1024();
        GetString(Section, Key, Result, 1024, Filename);
        return Result;
    }

    // Gives the value of a key as a number
    virtual UBOOL GetInt(const TCHAR *Section, const TCHAR *Key, INT &Value, const TCHAR *Filename)
    {
        TCHAR Text[80];
        if (GetString(Section, Key, Text, ARRAY_COUNT(Text), Filename)) {
            Value = appAtoi(Text);
            return 1;
        }
        return 0;
    }

    // Gives the value of a key as a number
    virtual UBOOL GetFloat(const TCHAR *Section, const TCHAR *Key, FLOAT &Value, const TCHAR *Filename)
    {
        TCHAR Text[80];
        if (GetString(Section, Key, Text, ARRAY_COUNT(Text), Filename)) {
            Value = appAtof(Text);
            return 1;
        }
        return 0;
    }

    // True and 1 are true
    virtual UBOOL GetBool(const TCHAR *Section, const TCHAR *Key, UBOOL &Value, const TCHAR *Filename)
    {
        TCHAR Text[80];
        if (GetString(Section, Key, Text, ARRAY_COUNT(Text), Filename)) {
            if (appStricmp(Text, L"True") == 0)
                Value = 1;
            else
                Value = appAtoi(Text) == 1;
            return 1;
        }
        return 0;
    }

    // Writes a number as the value of a key
    virtual void SetInt(const TCHAR *Section, const TCHAR *Key, INT Value, const TCHAR *Filename)
    {
        TCHAR Text[30];
        appSprintf(Text, L"%i", Value);
        SetString(Section, Key, Text, Filename);
    }

    // Writes a number as the value of a key
    virtual void SetFloat(const TCHAR *Section, const TCHAR *Key, FLOAT Value, const TCHAR *Filename)
    {
        TCHAR Text[30];
        appSprintf(Text, L"%f", Value);
        SetString(Section, Key, Text, Filename);
    }

    // Writes True or False as the value of a key
    virtual void SetBool(const TCHAR *Section, const TCHAR *Key, UBOOL Value, const TCHAR *Filename)
    {
        SetString(Section, Key, Value ? L"True" : L"False", Filename);
    }

    // Takes the names of the two main files
    virtual void Init(const TCHAR *InSystem, const TCHAR *InUser, UBOOL bUnknown)
    {
        SystemIni = InSystem;
        UserIni = InUser;
    }

    // Gives the value of a key as a string
    virtual UBOOL GetString(const TCHAR *Section, const TCHAR *Key, FString &Value, const TCHAR *Filename)
    {
        TCHAR Text[4096] = L"";
        UBOOL Result = GetString(Section, Key, Text, ARRAY_COUNT(Text), Filename);
        Value = Text;
        return Result;
    }

    // Writes the changed files and, when Read is set, forgets them. Without a name it means all.
    virtual void Flush(UBOOL Read, const TCHAR *Filename)
    {
        for (TMapIterator<FString, FConfigFile> It(*this); It; ++It)
            if (!Filename || appStricmp(*It.Key(), Filename) == 0)
                It.Value().Write(*It.Key());
        if (Read) {
            if (Filename)
                Remove(Filename);
            else
                Empty();
        }
    }

    // Keeps the file of a name from being written
    virtual void Detach(const TCHAR *Filename)
    {
        FConfigFile *File = Find(Filename, 1);
        if (File)
            File->NoSave = 1;
    }

    // Gives the file of a name, which it reads at the first time
    FConfigFile *Find(const TCHAR *InFilename, UBOOL CreateIfNotFound)
    {
        TCHAR Filename[256];
        appStrcpy(Filename, InFilename ? InFilename : *SystemIni);
        INT Len = appStrlen(Filename);
        if (Len < 5 || (Filename[Len - 4] != '.' && Filename[Len - 5] != '.'))
            appStrcat(Filename, L".ini");
        if (appStricmp(Filename, L"User.ini") == 0) {
            appStrcpy(Filename, *UserIni);
        } else if (appStricmp(Filename, L"System.ini") == 0) {
            appStrcpy(Filename, *SystemIni);
        } else if (appStricmp(Filename, L"UbiAccounts.ini") == 0) {
            TCHAR Folder[256];
            appGetWindowsProfileFolder(Folder);
            appSprintf(Filename, L"%s\\%s", Folder, L"UbiAccounts.ini");
        }
        FConfigFile *Result = TMap<FString, FConfigFile>::Find(Filename);
        if (!Result) {
            if (CreateIfNotFound) {
                Result = &Set(Filename, FConfigFile());
                Result->Read(Filename, GFileManager);
            } else if (GSecondFileManager && GSecondFileManager->FileSize(Filename) >= 0) {
                Result = &Set(Filename, (const FConfigFile &)FConfigFileCalled());
                Result->Read(Filename, GSecondFileManager);
            } else if (GFileManager->FileSize(Filename) >= 0) {
                Result = &Set(Filename, FConfigFile());
                Result->Read(Filename, GFileManager);
            }
        }
        return Result;
    }

    // Copies the value of a key into a buffer of Size characters
    virtual UBOOL GetString(const TCHAR *Section, const TCHAR *Key, TCHAR *Value, INT Size,
                            const TCHAR *Filename)
    {
        *Value = 0;
        FConfigFile *File = Find(Filename, 0);
        if (!File)
            return 0;
        FConfigSection *Values = File->Find(Section);
        if (!Values)
            return 0;
        FString *Text = Values->Find(Key);
        if (!Text)
            return 0;
        appStrncpy(Value, **Text, Size);
        return 1;
    }

    // Gives all lines of a section, one text behind the other
    virtual UBOOL GetSection(const TCHAR *Section, TCHAR *Result, INT Size, const TCHAR *Filename)
    {
        *Result = 0;
        FConfigFile *File = Find(Filename, 0);
        if (!File)
            return 0;
        FConfigSection *Values = File->Find(Section);
        if (!Values)
            return 0;
        TCHAR *End = Result;
        for (TMapIterator<FString, FString> It(*Values);
             It && End - Result + appStrlen(*It.Key()) + 1 < Size; ++It)
            End += appSprintf(End, L"%s=%s", *It.Key(), *It.Value()) + 1;
        *End = 0;
        return 1;
    }

    // Gives the values of a section. Force makes a section that is not there, Const
    // promises to change nothing.
    virtual FConfigSection *GetSectionPrivate(const TCHAR *Section, UBOOL Force, UBOOL Const,
                                                       const TCHAR *Filename)
    {
        FConfigFile *File = Find(Filename, Force);
        if (!File)
            return 0;
        FConfigSection *Values = File->Find(Section);
        if (!Values && Force)
            Values = &File->Set(Section, FConfigSection());
        if (Values && (Force || !Const))
            File->Dirty = 1;
        return Values;
    }

    // Changes the value of a key
    virtual void SetString(const TCHAR *Section, const TCHAR *Key, const TCHAR *Value, const TCHAR *Filename)
    {
        FConfigFile *File = Find(Filename, 1);
        FConfigSection *Values = File->Find(Section);
        if (!Values)
            Values = &File->Set(Section, FConfigSection());
        FString *Text = Values->Find(Key);
        if (!Text) {
            Values->Add(Key, Value);
            File->Dirty = 1;
        } else if (appStricmp(**Text, Value) != 0) {
            File->Dirty = appStrcmp(**Text, Value) != 0;
            *Text = Value;
        }
    }

    // Takes all values out of a section
    virtual void EmptySection(const TCHAR *Section, const TCHAR *Filename)
    {
        FConfigFile *File = Find(Filename, 0);
        if (File) {
            FConfigSection *Values = File->Find(Section);
            if (Values && TMapIterator<FString, FString>(*Values)) {
                Values->Empty();
                File->Dirty = 1;
            }
        }
    }

    // Writes the changed files and forgets all of them
    virtual void Exit() { Flush(1, 0); }
    virtual void Dump(FOutputDevice &Ar);

    // ~FConfigCacheIni: writes the changed files
    ~FConfigCacheIni()
    {
        Flush(1, 0);
    }
};

#endif // CAMPAIGN_CORE_CONFIG_CACHE_INI_H
