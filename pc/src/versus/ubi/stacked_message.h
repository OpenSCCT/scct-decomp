// stacked_message.h -- one line of the messages a HUD shows, as the script SBase.SHud has it
//
// Only a declaration: the file that includes this has read a header with FString before.
#ifndef VERSUS_UBI_STACKED_MESSAGE_H
#define VERSUS_UBI_STACKED_MESSAGE_H

#include "../build.h"
#include "../../unreal_types.h"

// SBase.SHud.StackedMessage: 0x18 bytes. SetMessage is an invented name.
struct FStackedMessage {
    void SetMessage(const FString &NewMessage) { Message = NewMessage; }

    FString Message;
    FLOAT StartedTime;
    INT StayInStackTime;
    BYTE prio;
};

#endif
