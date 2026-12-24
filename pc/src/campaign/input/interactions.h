// interactions.h -- UInteractions and UInteraction, what takes part in the keys and the drawing of a viewport
#ifndef CAMPAIGN_INPUT_INTERACTIONS_H
#define CAMPAIGN_INPUT_INTERACTIONS_H

#include "../core/containers.h"
#include "../object/object.h"

extern FName name_Initialized;     // constructed from the retail name "Initialized"

// Engine.Interactions: 0x28 bytes, 24 virtual functions
class UInteractions : public UObject {
public:
    virtual ~UInteractions();
};

// Engine.Interaction: 0x34 bytes, 24 virtual functions
class UInteraction : public UInteractions {
public:
    virtual ~UInteraction();

    BYTE unk_28[0xc];

    UBOOL ConsoleCommand(FString S);
    void eventInitialized();

    void execConsoleCommand(FFrame &Stack, void *const Result);
    void execInitialize(FFrame &Stack, void *const Result);
};

#endif // CAMPAIGN_INPUT_INTERACTIONS_H
