/* deleting_destructors.c -- deleting destructors that are still C stand-ins: each ends the object and
   frees it when bit 0 of the second argument is set */

#include "../../record_deletion.h"
#include "../../set_object_methods.h"
#include "../core/global_context.h"

extern void __fastcall destroy_FD3DTexture(struct Record *self);
extern void __fastcall destroy_FSceneNode(struct Record *self);
extern void __fastcall destroy_FMagmaFont(struct Record *self);
extern void __stdcall destroy_WTerminal(struct Record *self);
extern void __stdcall destroy_WLog(struct Record *self);
extern void __stdcall destroy_FConfigItem(struct Record *self);
extern void __stdcall destroy_WWizardDialog(struct Record *self);
extern void __stdcall destroy_WConfigWizard(struct Record *self);
extern void __stdcall destroy_WConfigPageSafeMode(struct Record *self);
extern void __stdcall destroy_FD3DIndexBuffer(struct Record *self);
extern void __stdcall destroy_FOutBunch(struct Record *self);

DELETE_RECORD(delete_WTerminal, destroy_WTerminal, free_on_heap)
DELETE_RECORD(delete_WLog, destroy_WLog, free_on_heap)
DELETE_RECORD(delete_FConfigItem, destroy_FConfigItem, free_on_heap)
DELETE_RECORD(delete_WWizardDialog, destroy_WWizardDialog, free_on_heap)
DELETE_RECORD(delete_WConfigWizard, destroy_WConfigWizard, free_on_heap)
DELETE_RECORD(delete_WConfigPageSafeMode, destroy_WConfigPageSafeMode, free_on_heap)
DELETE_RECORD(delete_FD3DTexture, destroy_FD3DTexture, free_on_heap)
DELETE_RECORD(delete_FD3DIndexBuffer, destroy_FD3DIndexBuffer, free_on_heap)
DELETE_RECORD(delete_FOutBunch, destroy_FOutBunch, free_on_heap)
DELETE_RECORD(delete_FSceneNode, destroy_FSceneNode, free_on_heap)
DELETE_RECORD(delete_FMagmaFont, destroy_FMagmaFont, free_on_heap)

/* What is left of a clDataSerialize after its members: the table of its base class. */
RESET_METHODS(destroy_clDataSerialize, methods_2e1f64)

/* The constructor of a record of four words, all 0. */
unsigned *__fastcall clear_4_words(unsigned *record)
{
    record[0] = 0;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0;
    return record;
}
