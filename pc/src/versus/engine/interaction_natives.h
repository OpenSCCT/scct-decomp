// interaction_natives.h -- Engine.Interaction with its script natives and events
#ifndef VERSUS_ENGINE_INTERACTION_NATIVES_H
#define VERSUS_ENGINE_INTERACTION_NATIVES_H

#include "../object/object_unmerged.h"
#include "../script/script_frame.h"

// The hardcoded name of the script event Interaction.Initialize calls; its spelling is not
// recovered.
const EName NAME_Unnamed_114c = (EName)0x114c;

// Engine.Interactions: 0x28 bytes, 22 virtual functions
class UInteractions : public UObject {
public:
    virtual ~UInteractions();
};

// Engine.Interaction: 0x34 bytes, 28 virtual functions. unreal_interaction.h declares the
// class without its natives; a unit includes one of the two headers.
class UInteraction : public UInteractions {
public:
    virtual ~UInteraction();
    virtual void VirtualSlot22();
    virtual void VirtualSlot23();
    virtual void VirtualSlot24();
    virtual void VirtualSlot25();
    virtual void VirtualSlot26();
    virtual void VirtualSlot27();

    BYTE unk_28[0xc];

    DECLARE_NATIVE(execInitialize)

    // Calls the script event the hardcoded name selects.
    void eventUnnamed_114c()
    {
        ProcessEvent(FindFunctionChecked(NAME_Unnamed_114c, 0), 0, 0);
    }
};

#endif // VERSUS_INTERACTION_NATIVES_H
