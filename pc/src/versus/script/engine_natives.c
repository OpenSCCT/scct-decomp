/* engine_natives.c -- small natives of the engine and of Core.Object that read next to nothing */
#include "native_arguments.h"

HANDLER(execIsPsx2, int)
{
    ++frame->code;
    *result = 0;
}

HANDLER(execLaunchContext, unsigned char)
{
    ++frame->code;
    *result = 0;
}

#define COMMAND_FILTER_ENABLED (*(int *)0x10c922e8u)
HANDLER(execEnableCommandFilter, void)
{
    ++frame->code;
    COMMAND_FILTER_ENABLED = 1;
}

HANDLER(execDisableCommandFilter, void)
{
    ++frame->code;
    COMMAND_FILTER_ENABLED = 0;
}

typedef void (__fastcall *KillEmitter)(struct ScriptObject *, void *);
typedef void (__fastcall *CrouchPawn)(struct ScriptObject *, void *, int);

HANDLER(execKill, void)
{
    KillEmitter *vtable;
    ++frame->code;
    vtable = *(KillEmitter **)self;
    vtable[80](self, unused_edx);
}

HANDLER(execForceCrouch, void)
{
    CrouchPawn *vtable;
    ++frame->code;
    vtable = *(CrouchPawn **)self;
    vtable[81](self, unused_edx, 0);
}

typedef struct Class {
    char unknown[0x28];
    struct Class *parent;
} Class;
typedef struct Mesh {
    char unknown[0x24];
    Class *type;
} Mesh;
typedef struct Actor {
    char before_mesh[0x1bc];
    Mesh *mesh;
    char before_instance[0x14];
    void *mesh_instance;
} Actor;
extern void __fastcall bind_mesh(Mesh *, void *, Actor *);
extern Vector *__stdcall root_delta(void *, Vector *);

void __fastcall execGetRootLocationDelta(Actor *actor, void *unused, struct ScriptFrame *frame, Vector *result)
{
    Mesh *mesh;
    Class *type;
    Vector delta;
    ++frame->code;
    mesh = actor->mesh;
    if (!mesh)
        return;
    for (type = mesh->type; type; type = type->parent) {
        if (type == (Class *)0x10cc0a78u) {
            bind_mesh(mesh, unused, actor);
            *result = *root_delta(actor->mesh_instance, &delta);
            return;
        }
    }
}
