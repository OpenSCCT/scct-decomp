// dyn_run_time.h -- the extension of the Quazal Net-Z library that sends parse trees
#ifndef CAMPAIGN_QUAZAL_DYN_RUN_TIME_H
#define CAMPAIGN_QUAZAL_DYN_RUN_TIME_H

#include "message.h"
#include "pseudo_global_variable.h"

namespace Quazal {

// A warning of the join request speaks of the DynRunTime extension. The members' names are invented.
class DynRunTime : public RootObject {
public:
    virtual ~DynRunTime();                                                              // slot 0
    virtual void WriteParseTrees(Message *message) = 0;                                 // slot 1: guess

    static PseudoGlobalVariable<DynRunTime *> s_pInstance;      // 0x1131b2b0
};

} // namespace Quazal

#endif // CAMPAIGN_QUAZAL_DYN_RUN_TIME_H
