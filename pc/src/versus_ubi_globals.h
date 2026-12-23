// versus_ubi_globals.h -- the online client and its connections
#ifndef VERSUS_UBI_GLOBALS_H
#define VERSUS_UBI_GLOBALS_H

#include "unreal_types.h"

class FGameServiceClient;
class FUbiClient;

extern FUbiClient *GUbiClient;
extern FGameServiceClient *GSocketClient;
extern unsigned int GSpareSockets[];
extern TCHAR GUbiAccountsDir[];
extern ANSICHAR GServiceVersion[];
extern _WORD GListenPort;

#endif
