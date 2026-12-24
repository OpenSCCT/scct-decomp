// editor_globals.h -- whether the editor, a client or a server runs
#ifndef CAMPAIGN_ENGINE_EDITOR_GLOBALS_H
#define CAMPAIGN_ENGINE_EDITOR_GLOBALS_H

#include "../../unreal_types.h"

extern UBOOL GIsEditor;                 // 0x11232794
extern UBOOL GIsClient;                 // 0x112327a0
extern UBOOL GIsServer;                 // 0x112327a4
extern UBOOL GIsScriptable;             // 0x11232790: script functions may run
extern UBOOL GUnk_11232798;             // read at seven places; a new level then makes no Havok world

#endif // CAMPAIGN_ENGINE_EDITOR_GLOBALS_H
