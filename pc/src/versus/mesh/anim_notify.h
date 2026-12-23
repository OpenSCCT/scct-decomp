// anim_notify.h -- the notifications an animation sends while it plays
#ifndef VERSUS_MESH_ANIM_NOTIFY_H
#define VERSUS_MESH_ANIM_NOTIFY_H

#include "../object/object.h"

class AActor;
class UMeshInstance;

// Engine.AnimNotify: 0x2c bytes, virtual table 0x30a3c0. The sound notifications derive from it in
// the header of the sound classes.
class UAnimNotify : public UObject {
public:
    INT Revision;                           // +0x28

    virtual ~UAnimNotify();
    virtual void PostEditChange();
    virtual void Notify(UMeshInstance *Instance, AActor *Owner);            // slot 22

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

// Engine.AnimNotify_Script: 0x30 bytes, virtual table 0x30a300
class UAnimNotify_Script : public UAnimNotify {
public:
    FName NotifyName;                       // +0x2c

    virtual ~UAnimNotify_Script();
    virtual void Notify(UMeshInstance *Instance, AActor *Owner);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

// Engine.AnimNotify_Scripted: 0x2c bytes, virtual table 0x30a360
class UAnimNotify_Scripted : public UAnimNotify {
public:
    virtual ~UAnimNotify_Scripted();
    virtual void Notify(UMeshInstance *Instance, AActor *Owner);

    void eventNotify(AActor *Owner)
    {
        struct {
            AActor *Owner;
        } Parms;
        Parms.Owner = Owner;
        ProcessEvent(FindFunctionChecked(NAME_Notify), &Parms);
    }

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static void InternalConstructor(void *Mem);
};

#endif // VERSUS_MESH_ANIM_NOTIFY_H
