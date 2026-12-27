// entry_level_queries.cpp -- script natives that ask the engine for the level behind the menus and
// for its online service

#include "../script/c_script_frame.h"
#include "../magma/magma_viewport.h"

struct EntryLevel {
    unsigned char unk_0[0x2c];
    void **actors;                          // the first one is the level's LevelInfo
};

struct GameEngine {
    unsigned char unk_0[0x40];
    void *online_service;
    unsigned char unk_44[0xf0];
    struct EntryLevel *entry_level;         // +0x134
};

struct PlayerLevel {
    unsigned char unk_0[0xf0];
    struct GameEngine *engine;
};

struct PlayerActor {
    unsigned char unk_0[0x1a4];
    struct PlayerLevel *level;
};

struct GuiPlayer {
    unsigned char unk_0[0x2c];
    struct Viewport *viewport;
};

// PlayerController.GetEntryLevel
extern "C" void __fastcall execGetEntryLevel(struct PlayerActor *self, unsigned reserved_edx,
    struct ScriptFrame *frame, void **result)
{
    ++frame->code;
    *result = self->level->engine->entry_level->actors[0];
}

// GUIController.IsOnlineAvailable
extern "C" void __fastcall execIsOnlineAvailable(struct GuiPlayer *self, unsigned reserved_edx,
    struct ScriptFrame *frame, int *result)
{
    ++frame->code;
    *result = self->viewport->actor->level->engine->online_service != 0;
}
