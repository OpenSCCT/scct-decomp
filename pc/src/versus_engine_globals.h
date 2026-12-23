// versus_engine_globals.h -- objects that the engine keeps one of
#ifndef VERSUS_ENGINE_GLOBALS_H
#define VERSUS_ENGINE_GLOBALS_H

#include "unreal_types.h"

class FSoundPackageFiles;
class UClient;
class UGlobalTempObjects;

extern BYTE GGUIRepeatAction;
extern UClient *GClient;
extern FSoundPackageFiles GSoundPackageFiles;
extern UGlobalTempObjects *GGlobalTempObjects;

class FStatGraph;
class UGUIList;
extern const ANSICHAR *GEngineCopyright;
extern const BYTE GEngineKeyBytes[];
extern INT GPendingFlushCount;
extern INT GObjBeginLoadCount;
extern INT GSerializedCount;
extern FStatGraph *GStatGraph;
extern UGUIList *GSortingList;

#endif
