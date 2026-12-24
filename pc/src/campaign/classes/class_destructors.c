/* Complete class destructors. Each installs its own vtable, runs the shared
   UObject cleanup, and continues into its base class destructor. */
#include "../../campaign_globals.h"
#include "class_destructor_tables.h"

extern int __fastcall conditional_destroy(void *object);

/* Only the vtable of the object counts here. The class itself lies in the header of its folder. */
struct DestroyedObject { const void *vtable; };

extern void __fastcall destroy_base_of_AESRA(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_members_067ea0(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_members_06a820(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_members_073320(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AKeypoint(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_ATriggers(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEHkConstraint(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEInteractObject(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_members_0b58d0(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AStaticMeshActor(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_UAnimNotify(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_UEHkObject(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_UProceduralShader(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_UTexTransform(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AMover(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AETwoHandedWeapon(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEOneHandedWeapon(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEAccessory(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AESwingingDoor(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEGlass(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEBaseCam(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEBaseTurret(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AESBPatchActor(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AESBRopeActor(struct DestroyedObject *self);
extern void __fastcall destroy_base_of_AEAIPawn(struct DestroyedObject *self);

void __fastcall destroy_AESRA(struct DestroyedObject *self)
{
    self->vtable = vtable_AESRA;
    conditional_destroy(self);
    destroy_base_of_AESRA(self);
}

void __fastcall destroy_members_067ea0(struct DestroyedObject *self)
{
    self->vtable = vtable_members_067ea0;
    conditional_destroy(self);
    destroy_base_of_members_067ea0(self);
}

void __fastcall destroy_members_06a820(struct DestroyedObject *self)
{
    self->vtable = vtable_members_06a820;
    conditional_destroy(self);
    destroy_base_of_members_06a820(self);
}

void __fastcall destroy_members_073320(struct DestroyedObject *self)
{
    self->vtable = vtable_members_073320;
    conditional_destroy(self);
    destroy_base_of_members_073320(self);
}

void __fastcall destroy_AKeypoint(struct DestroyedObject *self)
{
    self->vtable = vtable_AKeypoint;
    conditional_destroy(self);
    destroy_base_of_AKeypoint(self);
}

void __fastcall destroy_ATriggers(struct DestroyedObject *self)
{
    self->vtable = vtable_ATriggers;
    conditional_destroy(self);
    destroy_base_of_ATriggers(self);
}

void __fastcall destroy_AEHkConstraint(struct DestroyedObject *self)
{
    self->vtable = vtable_AEHkConstraint;
    conditional_destroy(self);
    destroy_base_of_AEHkConstraint(self);
}

void __fastcall destroy_AEInteractObject(struct DestroyedObject *self)
{
    self->vtable = vtable_AEInteractObject;
    conditional_destroy(self);
    destroy_base_of_AEInteractObject(self);
}

void __fastcall destroy_members_0b58d0(struct DestroyedObject *self)
{
    self->vtable = vtable_members_0b58d0;
    conditional_destroy(self);
    destroy_base_of_members_0b58d0(self);
}

void __fastcall destroy_AStaticMeshActor(struct DestroyedObject *self)
{
    self->vtable = vtable_AStaticMeshActor;
    conditional_destroy(self);
    destroy_base_of_AStaticMeshActor(self);
}

void __fastcall destroy_UAnimNotify(struct DestroyedObject *self)
{
    self->vtable = vtable_UAnimNotify;
    conditional_destroy(self);
    destroy_base_of_UAnimNotify(self);
}

void __fastcall destroy_UEHkObject(struct DestroyedObject *self)
{
    self->vtable = vtable_UEHkObject;
    conditional_destroy(self);
    destroy_base_of_UEHkObject(self);
}

void __fastcall destroy_UProceduralShader(struct DestroyedObject *self)
{
    self->vtable = vtable_UProceduralShader;
    conditional_destroy(self);
    destroy_base_of_UProceduralShader(self);
}

void __fastcall destroy_UTexTransform(struct DestroyedObject *self)
{
    self->vtable = vtable_UTexTransform;
    conditional_destroy(self);
    destroy_base_of_UTexTransform(self);
}

void __fastcall destroy_AMover(struct DestroyedObject *self)
{
    self->vtable = vtable_AMover;
    conditional_destroy(self);
    destroy_base_of_AMover(self);
}

void __fastcall destroy_AETwoHandedWeapon(struct DestroyedObject *self)
{
    self->vtable = vtable_AETwoHandedWeapon;
    conditional_destroy(self);
    destroy_base_of_AETwoHandedWeapon(self);
}

void __fastcall destroy_AEOneHandedWeapon(struct DestroyedObject *self)
{
    self->vtable = vtable_AEOneHandedWeapon;
    conditional_destroy(self);
    destroy_base_of_AEOneHandedWeapon(self);
}

void __fastcall destroy_AEAccessory(struct DestroyedObject *self)
{
    self->vtable = vtable_AEAccessory;
    conditional_destroy(self);
    destroy_base_of_AEAccessory(self);
}

void __fastcall destroy_AESwingingDoor(struct DestroyedObject *self)
{
    self->vtable = vtable_AESwingingDoor;
    conditional_destroy(self);
    destroy_base_of_AESwingingDoor(self);
}

void __fastcall destroy_AEGlass(struct DestroyedObject *self)
{
    self->vtable = vtable_AEGlass;
    conditional_destroy(self);
    destroy_base_of_AEGlass(self);
}

void __fastcall destroy_AEBaseCam(struct DestroyedObject *self)
{
    self->vtable = vtable_AEBaseCam;
    conditional_destroy(self);
    destroy_base_of_AEBaseCam(self);
}

void __fastcall destroy_AEBaseTurret(struct DestroyedObject *self)
{
    self->vtable = vtable_AEBaseTurret;
    conditional_destroy(self);
    destroy_base_of_AEBaseTurret(self);
}

void __fastcall destroy_AESBPatchActor(struct DestroyedObject *self)
{
    self->vtable = vtable_AESBPatchActor;
    conditional_destroy(self);
    destroy_base_of_AESBPatchActor(self);
}

void __fastcall destroy_AESBRopeActor(struct DestroyedObject *self)
{
    self->vtable = vtable_AESBRopeActor;
    conditional_destroy(self);
    destroy_base_of_AESBRopeActor(self);
}

void __fastcall destroy_AEAIPawn(struct DestroyedObject *self)
{
    self->vtable = vtable_AEAIPawn;
    conditional_destroy(self);
    destroy_base_of_AEAIPawn(self);
}
