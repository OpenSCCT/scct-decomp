/* versus_sbase_lan_client_games.c -- SBase script native
   SLANClientLink.GetbGamesInARowPlaying.
   The x86 native handler ABI passes the receiver in ecx, followed by the script frame and
   result pointer on the stack. */
#include "versus_native_registration.h"
#define HANDLER(name, result_type) \
    void __fastcall name(struct ScriptObject *self, void *unused_edx, \
                         struct ScriptFrame *frame, result_type *result)
/* Steam 252084 initializes its UnrealScript native table at this image VA. */
#define DISPATCH ((VmHandler * const *)0x10c819d8u)

/* One entry of the LAN game list, 0xa8 bytes; this unit reads only the flag at 0x10. */
struct LanGame {
    unsigned char unk_00[0x10];
    int in_a_row_playing;
    unsigned char unk_14[0xa8 - 0x14];
};

/* The part of an SLANClientLink this unit reads: how many list entries are valid. */
struct LanClientLink {
    unsigned char unk_00[0x32c];
    int game_count;
};

/* The LAN game list the client link fills. */
#define LAN_GAMES (*(struct LanGame **)0x10c9cf4cu)

/* step: evaluate the next expression of the frame into result. */
static __forceinline void step(struct ScriptFrame *frame, void *result)
{
    struct ScriptObject *receiver = frame->object;
    unsigned int opcode = *frame->code++;
    DISPATCH[opcode](receiver, opcode, frame, result);
}

/* execGetbGamesInARowPlaying: SBase.SLANClientLink.GetbGamesInARowPlaying, the flag of the
   listed game with the given index, or false past the end of the list. */
HANDLER(execGetbGamesInARowPlaying, int)
{
    int index = 0;
    step(frame, &index);
    ++frame->code;
    if (index < ((struct LanClientLink *)self)->game_count) {
        *result = LAN_GAMES[index].in_a_row_playing;
    } else {
        *result = 0;
    }
}
