// commandlet.h -- UCommandlet, a program that the command line starts
#ifndef CAMPAIGN_OBJECT_COMMANDLET_H
#define CAMPAIGN_OBJECT_COMMANDLET_H

#define UNREAL_COMMANDLET_H             // this header takes the place of unreal_commandlet.h

#include "../core/containers.h"
#include "object.h"

// Core.Commandlet: 0x1dc bytes, 25 virtual functions
class UCommandlet : public UObject {
public:
    virtual INT Main(const TCHAR *Parms);       // 24

    FStringNoInit HelpCmd;
    FStringNoInit HelpOneLiner;
    FStringNoInit HelpUsage;
    FStringNoInit HelpWebLink;
    FStringNoInit HelpParm[16];
    FStringNoInit HelpDesc[16];
    BITFIELD LogToStdout : 1;                   // 0x1d8
    BITFIELD IsServer : 1;
    BITFIELD IsClient : 1;
    BITFIELD IsEditor : 1;
    BITFIELD LazyLoad : 1;
    BITFIELD ShowErrorCount : 1;
    BITFIELD ShowBanner : 1;

    DECLARE_NATIVE(execMain)
};

#endif // CAMPAIGN_OBJECT_COMMANDLET_H
