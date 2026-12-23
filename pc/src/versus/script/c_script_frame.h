/* c_script_frame.h -- the running script function as the C natives see it */
#ifndef VERSUS_SCRIPT_C_SCRIPT_FRAME_H
#define VERSUS_SCRIPT_C_SCRIPT_FRAME_H

struct ScriptNode;
struct ScriptObject;

struct ScriptFrame {
    void *vfptr;
    struct ScriptNode *node;
    struct ScriptObject *object;
    unsigned char *code;
    unsigned char *locals;
};

#endif
