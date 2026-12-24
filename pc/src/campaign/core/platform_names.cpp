// platform_names.cpp -- folders, names and the package extension of the platform the data is made for
#include "app_strings.h"
#include "app_text.h"
#include "platform_windows.h"
#include <string.h>

// The platform whose data the program reads or builds. All names in this file are invented.
enum ETargetPlatform {
    TP_Xbox = 1,
    TP_PlayStation2 = 2,
    TP_GameCube = 3,
    TP_Windows = 4,
};

extern ETargetPlatform GTargetPlatform;         // 0x111c8b64
extern TCHAR GDataFolder[16];                   // 0x112528c4
extern TCHAR GPlatformTag[16];                  // 0x112528e4
extern ANSICHAR GAnsiDataFolder[16];            // 0x11252904
extern TCHAR GPlatformName[14];                 // 0x11252914
extern TCHAR GPackageExtension[];               // 0x111c8c4c

// appDataFolder: the folder of the platform's data
const TCHAR *appDataFolder()
{
    switch (GTargetPlatform) {
    case TP_Xbox:
        appStrcpy(GDataFolder, L"DataXb\\");
        return GDataFolder;
    case TP_PlayStation2:
        appStrcpy(GDataFolder, L"DataPSX2\\");
        return GDataFolder;
    case TP_GameCube:
        appStrcpy(GDataFolder, L"DataGCN\\");
        return GDataFolder;
    case TP_Windows:
        appStrcpy(GDataFolder, L"Data\\");
        return GDataFolder;
    default:
        appStrcpy(GDataFolder, L"");
        return GDataFolder;
    }
}

// appPlatformTag: the platform's name in capital letters
const TCHAR *appPlatformTag()
{
    switch (GTargetPlatform) {
    case TP_Xbox:
        appStrcpy(GPlatformTag, L"XBOX");
        return GPlatformTag;
    case TP_PlayStation2:
        appStrcpy(GPlatformTag, L"PSX2");
        return GPlatformTag;
    case TP_GameCube:
        appStrcpy(GPlatformTag, L"GCN");
        return GPlatformTag;
    case TP_Windows:
        appStrcpy(GPlatformTag, L"PC");
        return GPlatformTag;
    default:
        appStrcpy(GPlatformTag, L"");
        return GPlatformTag;
    }
}

// appAnsiDataFolder: the folder of the platform's data, for the sound library
const ANSICHAR *appAnsiDataFolder()
{
    switch (GTargetPlatform) {
    case TP_Xbox:
        strcpy(GAnsiDataFolder, "DataXb\\");
        return GAnsiDataFolder;
    case TP_PlayStation2:
        strcpy(GAnsiDataFolder, "DataPSX2\\");
        return GAnsiDataFolder;
    case TP_GameCube:
        strcpy(GAnsiDataFolder, "DataGCN\\");
        return GAnsiDataFolder;
    case TP_Windows:
        strcpy(GAnsiDataFolder, "Data\\");
        return GAnsiDataFolder;
    default:
        strcpy(GAnsiDataFolder, "Data\\");
        return GAnsiDataFolder;
    }
}

// appPackageExtension: the extension of the platform's script packages
const TCHAR *appPackageExtension()
{
    switch (GTargetPlatform) {
    case TP_Xbox:
        appStrcpy(GPackageExtension, L".ubx");
        return GPackageExtension;
    case TP_PlayStation2:
        appStrcpy(GPackageExtension, L".upx");
        return GPackageExtension;
    case TP_GameCube:
        appStrcpy(GPackageExtension, L".ugx");
        return GPackageExtension;
    case TP_Windows:
        appStrcpy(GPackageExtension, L".u");
        return GPackageExtension;
    default:
        appStrcpy(GPackageExtension, L".u");
        return GPackageExtension;
    }
}

// appIsDataFolderWritable: whether files can be written into the folder of the platform's data
bool appIsDataFolderWritable()
{
    TCHAR Path[256];
    appSprintf(Path, L"%s..\\%hs", appBaseDir(), appAnsiDataFolder());
    return IsFolderWritable(Path);
}

// appPlatformName: the platform's name
const TCHAR *appPlatformName()
{
    switch (GTargetPlatform) {
    case TP_Xbox:
        appStrcpy(GPlatformName, L"Xbox");
        return GPlatformName;
    case TP_PlayStation2:
        appStrcpy(GPlatformName, L"PSX2");
        return GPlatformName;
    case TP_GameCube:
        appStrcpy(GPlatformName, L"GCN");
        return GPlatformName;
    case TP_Windows:
        appStrcpy(GPlatformName, L"PC");
        return GPlatformName;
    default:
        appStrcpy(GPlatformName, L"PC");
        return GPlatformName;
    }
}
