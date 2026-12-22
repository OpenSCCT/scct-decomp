// versus_mgm_link_actions.cpp -- what the frame and sound actions of the Magma library do
//
// The class names follow the menu file reader (versus_mgm_reader_objects.h). Execute is the third
// slot of the vtables at 0x10bf0dc4 and 0x10bf1ca4. The method names are invented.

#include "versus_mgm_elements.h"

// Takes the linked area to a frame.
class MgmFrameAction : public MgmAction {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();

    MgmAreaLink Link;
    INT Frame;
};

// Plays a sound of the menus.
class MgmSoundAction : public MgmAction {
public:
    virtual void Accept(MgmVisitor &Visitor);
    virtual void Execute();

    INT Sound;
};

// Plays the sounds of the menus.
class MgmSoundPlayer {
public:
    virtual void PlayerSlot0();
    virtual void PlayerSlot1();
    virtual void Play(INT Sound);
};

extern MgmSoundPlayer *GMgmSoundPlayer;

// MgmFrameAction::Execute
void MgmFrameAction::Execute()
{
    if (Link.Area)
        Link.Area->SetTime(Link.Area->MillisecondsPerFrame * Frame * 0.001f, 1);
}

// MgmSoundAction::Execute
void MgmSoundAction::Execute()
{
    if (GMgmSoundPlayer)
        GMgmSoundPlayer->Play(Sound);
}
