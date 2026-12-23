// object_globals.h -- flags of the object system
#ifndef VERSUS_CLASSES_OBJECT_GLOBALS_H
#define VERSUS_CLASSES_OBJECT_GLOBALS_H

#include "../../unreal_types.h"

extern UBOOL GNoGarbageCollection;    // name invented
extern UBOOL GPurgeNativeObjects;
extern UBOOL GShowConflicts;
extern UBOOL GLazyLoad;
extern INT GRegistrationDepth;
extern UBOOL GForceUnicodeSave;

class FExec;
class FOutputDevice;
class FSharedTable;
class UClass;
extern TCHAR GUserIni[];
extern TCHAR GIni[1024];
extern TCHAR GWindowsDir[256];
extern TCHAR GSystemDir[256];
extern TCHAR GModuleFile[256];
extern TCHAR UserPath[];    // the user's own folder, or empty
extern TCHAR PathResult[];    // the text GetPathName and GetFullName return; name invented
extern INT GUniqueNameCount;
extern DWORD GCRCTable[256];
extern UClass *GClassPrimeRoot;
extern FExec *GExec;
extern FOutputDevice *GLogHook;    // a second device that gets every line
extern TCHAR GErrorHist[4096];
extern FSharedTable *GSharedTable;
extern DWORD GSharedTableThreadId;

class UPackage;
struct FPackageFileName;

extern DWORD GObjInitialized;
extern UClass *MaterialClass;
extern UPackage *CorePackage;
extern FPackageFileName GPackageFileNames[];
extern INT SortDirection;

#endif
