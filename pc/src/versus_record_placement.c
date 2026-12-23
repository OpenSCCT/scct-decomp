/* versus_record_placement.c -- the class callbacks that initialize packages, script records and
   channels in place */

#include "versus_object_records.h"
#include "versus_object_tables.h"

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

/* place_UFunction */
void place_UFunction(struct struct_header *function)
{
    if (function) {
        function->unk_3c = 0;
        function->unk_40 = 0;
        function->field.object.methods = vtable_UFunction;
    }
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
