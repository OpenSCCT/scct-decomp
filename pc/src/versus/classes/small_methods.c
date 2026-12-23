/* small_methods.c -- deleting destructors, placement and copy helpers that are still C stand-ins */

#include "../../record_deletion.h"
#include "../object/object_records.h"
#include "../object/object_tables.h"
#include "../../set_object_methods.h"
#include "../core/global_context.h"
#include "../../record_copy.h"

extern void __fastcall destroy_FD3DTexture(struct Record *self);
extern void __fastcall destroy_FSceneNode(struct Record *self);
extern void __fastcall destroy_FMagmaFont(struct Record *self);
extern void __fastcall destroy_FGeometricNode(struct Record *self);
extern void __fastcall destroy_FGeometricSplitX(struct Record *self);
extern void __fastcall destroy_FGeometricSplitY(struct Record *self);
extern void __fastcall destroy_FGeometricSplitZ(struct Record *self);
extern void __stdcall destroy_WTerminal(struct Record *self);
extern void __stdcall destroy_WLog(struct Record *self);
extern void __stdcall destroy_FConfigItem(struct Record *self);
extern void __stdcall destroy_WWizardDialog(struct Record *self);
extern void __stdcall destroy_WConfigWizard(struct Record *self);
extern void __stdcall destroy_WConfigPageSafeMode(struct Record *self);
extern void __stdcall destroy_FD3DIndexBuffer(struct Record *self);
extern void __stdcall destroy_FOutBunch(struct Record *self);
extern void __stdcall release_record(struct Record *object);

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
DELETE_RECORD(delete_FGeometricNode, destroy_FGeometricNode, free_on_heap)
DELETE_RECORD(delete_FGeometricSplitX, destroy_FGeometricSplitX, free_on_heap)
DELETE_RECORD(delete_FGeometricSplitY, destroy_FGeometricSplitY, free_on_heap)
DELETE_RECORD(delete_FGeometricSplitZ, destroy_FGeometricSplitZ, free_on_heap)

/* FAKEMATCH: the original passes a field word as a stack argument; this one-member struct only
   steers that stack slot. */
struct Argument { unsigned value; };

/* FAKEMATCH: the original passes this word as a stack argument; this one-member struct only
   steers that stack slot. */
struct stack_word { unsigned int value; };

RESET_METHODS(set_methods_1798c0, methods_2ff8d0)
RESET_METHODS(destroy_CProxyHandler, methods_2e15f8)
RESET_METHODS(set_methods_268640, methods_2e124c)
RESET_METHODS(destroy_clData, methods_2e12b4)
RESET_METHODS(destroy_clDataSerialize, methods_2e1f64)

struct Record4 { unsigned int data[1]; };

struct Record8 { unsigned int data[2]; };

struct Record32 { unsigned int data[8]; };

CONSTRUCT_COPIES(Record8, Record8)
CONSTRUCT_RANGE(Record8, Record8)
CONSTRUCT_COPIES(Record4, Record4)
CONSTRUCT_RANGE(Record4, Record4)
CONSTRUCT_COPIES(Record32, Record32)
CONSTRUCT_RANGE(Record32, Record32)

unsigned __fastcall read_word_004c50(const unsigned char *self)
{
    return *(const unsigned *)(self + 420);
}

unsigned int __fastcall UState_slot_26_r00cda0(void *self)
{
    return *(const unsigned int *)((const unsigned char *)self + 0x34);
}

unsigned int __fastcall UTextBufferFactory_slot_23_r015b00(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5, struct stack_word arg6, struct stack_word arg7, struct stack_word arg8, struct stack_word arg9)
{
    return 0;
}

unsigned int __fastcall UTextBufferFactory_slot_24_r015b10(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5, struct stack_word arg6)
{
    return 0;
}

/* place_UPackage */
void place_UPackage(struct package_header *package)
{
    if (package) {
        package->object.methods = vtable_UPackage;
        package->unk_30 = 0;
    }
}

/* place_UStruct */
void place_UStruct(struct struct_header *record)
{
    if (record) {
        record->field.object.methods = vtable_UStruct;
        record->unk_3c = 0;
        record->unk_40 = 0;
    }
}

/* place_UFunction */
void place_UFunction(struct struct_header *function)
{
    if (function) {
        function->unk_3c = 0;
        function->unk_40 = 0;
        function->field.object.methods = vtable_UFunction;
    }
}

/* place_UState */
void place_UState(struct state_header *state)
{
    if (state) {
        state->record.unk_3c = 0;
        state->record.unk_40 = 0;
        state->record.field.object.methods = vtable_UState;
        state->unk_80 = 0;
        state->unk_84 = 0;
    }
}

unsigned char __fastcall UClassProperty_slot_39_r03ef50(void *self)
{
    return 5;
}

unsigned int __fastcall UState_slot_36_r03f410(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4)
{
    return 0;
}

void __fastcall AInfo_slot_77_r04a010(void *self, struct stack_word arg1, struct stack_word arg2)
{
}

void __fastcall UObject_slot_6_r04a550(void *self, struct stack_word arg1)
{
}

unsigned int __fastcall UObject_slot_0_r04a560(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3)
{
    return 0;
}

unsigned int __fastcall UState_slot_44_r0543a0(void *self, struct stack_word arg1, struct stack_word arg2)
{
    return 0;
}

unsigned int __fastcall UArrayProperty_slot_31_r055aa0(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3)
{
    return 1;
}

void __fastcall UArrayProperty_slot_22_r0562c0(void *self, struct stack_word arg1)
{
    *(unsigned int *)((unsigned char *)self + 0x58) = arg1.value;
}

unsigned int __fastcall UMapProperty_slot_29_r056580(void *self, struct stack_word arg1, struct stack_word arg2)
{
    return 1;
}

void __fastcall UMapProperty_slot_30_r056590(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3)
{
}

void __fastcall ACamera_slot_83_r0565d0(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4)
{
}

void __fastcall UPersistentData_slot_71_r068d40(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5, struct stack_word arg6, struct stack_word arg7, struct stack_word arg8, struct stack_word arg9)
{
}

unsigned char __fastcall UPersistentData_slot_68_r068da0(void *self)
{
    return 0;
}

unsigned char __fastcall UConstantColor_slot_30_r068db0(void *self)
{
    return 1;
}

void __fastcall UPersistentData_slot_49_r068f10(void *self, struct stack_word arg1)
{
    *(unsigned int *)((unsigned char *)self + 0x10) = arg1.value;
}

void __fastcall UObject_slot_15_r068f20(void *self)
{
}

unsigned int __fastcall UState_slot_27_r069ef0(void *self)
{
    return *(const unsigned int *)((const unsigned char *)self + 0x28);
}

unsigned int __fastcall UObject_slot_11_r06ac20(void *self)
{
    return 0;
}

unsigned int __fastcall UEnum_slot_23_r071b80(void *self)
{
    return 1;
}

unsigned int __fastcall UObject_slot_1_r071bb0(void *self, struct stack_word arg1)
{
    return 0;
}

unsigned int __fastcall UPrimitive_slot_27_r09e980(void *self, struct stack_word arg1)
{
    return 1;
}

void __fastcall UGUIHorzList_slot_44_r09e990(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5, struct stack_word arg6)
{
}

void __fastcall UPersistentData_slot_42_r09e9a0(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5, struct stack_word arg6, struct stack_word arg7)
{
}

void __fastcall UPersistentData_slot_47_r09e9b0(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3, struct stack_word arg4, struct stack_word arg5)
{
}

/* place_UPalette */
void place_UPalette(struct palette_header *palette)
{
    if (palette) {
        palette->object.methods = vtable_UPalette;
        palette->colors.data = 0;
        palette->colors.count = 0;
        palette->colors.capacity = 0;
        palette->unk_34 = 0;
        palette->unk_38 = 0;
    }
}

unsigned __fastcall read_word_0a51c0(const unsigned char *self)
{
    return *(const unsigned *)(self + 20);
}

void * __fastcall UProxyBitmapMaterial_slot_36_r0a6660(void *self, struct stack_word arg1, struct stack_word arg2, struct stack_word arg3)
{
    return self;
}

unsigned int __fastcall UNetPendingLevel_slot_23_r0a80a0(void *self)
{
    return *(const unsigned int *)((const unsigned char *)self + 0xec);
}

void * __fastcall UTexMatrix_slot_35_r0a9d10(void *self, struct stack_word arg1)
{
    return (unsigned char *)self + 0x58;
}

/* place_UActorChannel */
void place_UActorChannel(struct actor_channel *channel)
{
    int array;

    if (channel) {
        channel->object.methods = vtable_UActorChannel;
        for (array = 0; array < 3; ++array) {
            channel->unk_80[array].data = 0;
            channel->unk_80[array].count = 0;
            channel->unk_80[array].capacity = 0;
        }
    }
}

unsigned __fastcall read_word_0f3d80(const unsigned char *self)
{
    return *(const unsigned *)(self + 12);
}

unsigned int __fastcall UVertexBuffer_slot_22_r10a650(void *self)
{
    return *(const unsigned int *)((const unsigned char *)self + 0x38);
}

unsigned int __fastcall ASDisk_slot_79_r10bd10(void *self)
{
    return ~0u;
}

unsigned __fastcall read_word_112a10(const unsigned char *self)
{
    return *(const unsigned *)(self + 8);
}

unsigned *__fastcall clear_4_words(unsigned *record)
{
    record[0] = 0;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0;
    return record;
}

unsigned *__fastcall clear_5_words(unsigned *record)
{
    record[0] = 0;
    record[1] = 0;
    record[2] = 0;
    record[3] = 0;
    record[4] = 0;
    return record;
}

void __fastcall write_word_1710c0(unsigned char *self, struct Argument arg)
{
    *(unsigned *)(self + 32) = arg.value;
}

void __fastcall write_word_239990(unsigned char *self, struct Argument arg)
{
    *(unsigned *)(self + 200) = arg.value;
}

void __fastcall write_word_2399a0(unsigned char *self, struct Argument arg)
{
    *(unsigned *)(self + 204) = arg.value;
}

void __fastcall write_word_2399b0(unsigned char *self, struct Argument arg)
{
    *(unsigned *)(self + 208) = arg.value;
}

void __fastcall write_word_2399c0(unsigned char *self, struct Argument arg)
{
    *(unsigned *)(self + 212) = arg.value;
}
