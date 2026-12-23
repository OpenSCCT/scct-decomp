/* controller_natives.c -- whether a player plays here, and the script natives that take a player off
   the server and wait for a movement to end */

#include "../script/c_script_frame.h"

struct Class {
    unsigned char unk_0[0x28];
    const struct Class *super;
};
struct Player {
    unsigned char unk_0[0x24];
    const struct Class *type;
};
struct Engine;
struct EngineMethods {
    void *before_disconnect[26];
    void (__fastcall *disconnect)(struct Engine *);
};
struct Engine {
    const struct EngineMethods *methods;
};
struct Level {
    unsigned char unk_0[0xf0];
    struct Engine *engine;
};
struct StateFrame {
    unsigned char unk_0[0x24];
    int latent_action;
};
struct Controller {
    unsigned char unk_0[0xc];
    struct StateFrame *state;
    unsigned char unk_10[0x1a4 - 0x10];
    struct Level *level;
    unsigned char unk_1a8[0x1f8 - 0x1a8];
    float latent_float;
    unsigned char unk_1fc[0x4a4 - 0x1fc];
    const struct Player *player;
};

/* The numbers of the native functions that a state's code goes on polling. */
enum {
    POLL_FinishInterpolation = 302,
    POLL_Sleep = 384,
    POLL_FinishRotation = 509
};

/* APlayerController::IsLocalPlayerController: whether the player is a window of this machine */
int __fastcall APlayerController_IsLocalPlayerController(const struct Controller *self)
{
    const struct Class *type;
    if (self->player) {
        for (type = self->player->type; type; type = type->super)
            if (type == (const struct Class *)0x10cbc930u)
                return 1;
    }
    return 0;
}

/* APlayerController::execDisconnect */
void __fastcall APlayerController_execDisconnect(struct Controller *self, unsigned reserved_edx,
                                                 struct ScriptFrame *frame, void *result)
{
    struct Engine *engine;
    ++frame->code;
    engine = self->level->engine;
    engine->methods->disconnect(engine);
}

/* AController::execStopWaiting: ends a Sleep */
void __fastcall AController_execStopWaiting(struct Controller *self, unsigned reserved_edx,
                                            struct ScriptFrame *frame, void *result)
{
    ++frame->code;
    if (self->state->latent_action == POLL_Sleep)
        self->latent_float = -1.0f;
}

/* AController::execFinishRotation */
void __fastcall AController_execFinishRotation(struct Controller *self, unsigned reserved_edx,
                                               struct ScriptFrame *frame, void *result)
{
    ++frame->code;
    self->state->latent_action = POLL_FinishRotation;
}

/* AActor::execFinishInterpolation */
void __fastcall AActor_execFinishInterpolation(struct Controller *self, unsigned reserved_edx,
                                               struct ScriptFrame *frame, void *result)
{
    ++frame->code;
    self->state->latent_action = POLL_FinishInterpolation;
}
