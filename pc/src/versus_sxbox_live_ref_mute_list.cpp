// versus_sxbox_live_ref_mute_list.cpp -- the PC build keeps no list of muted players
#include "versus_splayer_moves.h"

// The array and string members of a script class: the class object supplies their values.
template<class T> class TArrayNoInit : public TArray<T> {
};
class FStringNoInit : public FString {
};
#include "versus_sxbox_live_ref.h"

// SBase.SXBoxLiveRef.MuteListCheck: does nothing with the player's two part identifier.
void USXBoxLiveRef::execMuteListCheck(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(IdLow);
    P_GET_INT(IdHigh);
    P_FINISH;
}

// Scaffolding for the link, not part of the unit.
typedef void (USXBoxLiveRef::*LiveNative)(FFrame &Stack, RESULT_DECL);
void EscapeNative(LiveNative);
void Driver_MuteList()
{
    EscapeNative(&USXBoxLiveRef::execMuteListCheck);
}
