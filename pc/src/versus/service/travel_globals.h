// travel_globals.h -- the state of a travel to another map or server
#ifndef VERSUS_SERVICE_TRAVEL_GLOBALS_H
#define VERSUS_SERVICE_TRAVEL_GLOBALS_H

#include "../../unreal_types.h"

class FTravelLauncher;
class FTravelListener;
class ULANErrorHandler;

extern FTravelListener *GTravelListener;
extern FTravelLauncher *GTravelLauncher;
extern INT GTravelKey1;
extern INT GTravelKey2;
extern UBOOL GTravelPending;
extern double GTravelStartTime;
extern ULANErrorHandler *GTravelNotifyObject;
extern TCHAR GJoinIpAddress[64];
extern INT GJoinIpPort;

class AActor;
extern AActor *GAttacker1;
extern AActor *GAttacker2;
extern AActor *GDefender1;
extern AActor *GDefender2;

extern INT _server_version;
extern INT _server_locked;
extern INT _server_punkbuster;

#endif
