// reflex_sight_attach.h -- AEReflexSightAttach
#ifndef CAMPAIGN_GAME_OBJECTS_REFLEX_SIGHT_ATTACH_H
#define CAMPAIGN_GAME_OBJECTS_REFLEX_SIGHT_ATTACH_H

#include "scope_attachment.h"

// Echelon.EReflexSightAttach: 0x454 bytes, 186 virtual functions
class AEReflexSightAttach : public AEScopeAttachment {
public:

    virtual ~AEReflexSightAttach() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual eUseViewDir GetViewDir(FRotator &viewRot);
    virtual UBOOL AdjustAccuracy(FLOAT &base, FLOAT &movementMod, FLOAT &returnMod);

    DECLARE_LAZY_CLASS_IN(AEReflexSightAttach, L"Echelon")
};

#endif // CAMPAIGN_GAME_OBJECTS_REFLEX_SIGHT_ATTACH_H
