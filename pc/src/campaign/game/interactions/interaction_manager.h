// interaction_manager.h -- UEInteractionManager
#ifndef CAMPAIGN_GAME_INTERACTIONS_INTERACTION_MANAGER_H
#define CAMPAIGN_GAME_INTERACTIONS_INTERACTION_MANAGER_H

#include "../../object/object.h"

class AEInteractObject;
class APlayerController;
class UGlobalInteractionManager;

// Engine.EInteractionManager: 0x40 bytes, 24 virtual functions
class UEInteractionManager : public UObject {
public:
    TArrayNoInit<AEInteractObject *> Interactions;
    INT SelectedInteractions;
    UGlobalInteractionManager *GIM;
    APlayerController *m_PC;

    UEInteractionManager();
    virtual ~UEInteractionManager() { ConditionalDestroy(); }

    void linkToGIM(APlayerController *, UGlobalInteractionManager *);
    void addInteractObj(AEInteractObject *);
    void removeInteractionObj(AEInteractObject *);
    bool NextInteract();
    bool PreviousInteract();
    INT GetNbInteractions();
    AEInteractObject *GetCurrentInteraction();
    AEInteractObject *GetInteraction(INT iInteraction);

    // Functions that scripts call.
    void execPostInteract(FFrame &Stack, void *const Result);
    void execInteract(FFrame &Stack, void *const Result);
    void execInitInteract(FFrame &Stack, void *const Result);
    void execRemoveInteractionObj(FFrame &Stack, void *const Result);
    void execAddInteractionObj(FFrame &Stack, void *const Result);
    void execShowExit(FFrame &Stack, void *const Result);
    void execIsPresent(FFrame &Stack, void *const Result);
    void execSelectNextItem(FFrame &Stack, void *const Result);
    void execSelectPreviousItem(FFrame &Stack, void *const Result);
    void execGetNbInteractions(FFrame &Stack, void *const Result);
    void execCPPGetCurrentInteraction(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(UEInteractionManager, L"Engine")
};

#endif // CAMPAIGN_GAME_INTERACTIONS_INTERACTION_MANAGER_H
