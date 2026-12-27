// url_defaults.cpp -- the static strings of FURL: the parts that a new address starts with
//
// FURL::StaticInit reads them from the section [URL] of the configuration.
#include "../build.h"
#include "url.h"

FString FURL::DefaultProtocol;
FString FURL::DefaultProtocolDescription;
FString FURL::DefaultName;
FString FURL::DefaultMap;
FString FURL::DefaultLocalMap;
FString FURL::DefaultHost;
FString FURL::DefaultPortal;
FString FURL::DefaultMapExt;
FString FURL::DefaultSaveExt;
