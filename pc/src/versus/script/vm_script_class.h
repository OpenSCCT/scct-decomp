/* vm_script_class.h -- the part of a class object the Core class natives read (class_natives.c) */
#ifndef VERSUS_SCRIPT_VM_SCRIPT_CLASS_H
#define VERSUS_SCRIPT_VM_SCRIPT_CLASS_H

/* A class object: its name and the class it extends. The names are invented. */
struct ScriptClass {
    unsigned char unk_00[0x20];
    int name;
    unsigned char unk_24[0x28 - 0x24];
    struct ScriptClass *super;
};

#endif
