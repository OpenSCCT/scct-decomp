// versus_net_connection_url_ends.cpp -- the destructor of a game address, for the link only
//
// Not a recorded source. The unit is versus-vd-a7d70, whose file names the class otherwise. The
// unwind code of the UNetConnection constructor calls this destructor.
#include "versus_viewport_classes.h"

class FURL {
public:
    ~FURL();

    FString Protocol;
    FString Host;
    INT Port;
    FString Map;
    TArray<FString> Op;
    FString Portal;
    INT Valid;
};

// FURL::~FURL
FURL::~FURL() {}
