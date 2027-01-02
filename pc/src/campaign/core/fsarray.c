// fsarray.c -- FSArray resize.

#include "fsarray.h"
#include "../../campaign_globals.h"

void __fastcall resize_fsarray(struct RawFSArray *array, struct ArraySize stride)
{
    struct ArrayTag tag;
    tag.text = fsarray_tag;
    array->buffer.bytes = resize_heap->methods->resize(
        resize_heap, array->buffer.bytes, array->buffer, array->count * stride.value, tag);
}

void __fastcall remove_fsarray_range(struct RawFSArray *array, struct ArraySize index,
                                     struct ArraySize amount, struct ArraySize stride)
{
    struct ArrayTag tag;
    struct ArraySize bytes;
    if (amount.value) {
        array_move(array->buffer.bytes + index.value * stride.value,
                   array->buffer.bytes + (index.value + amount.value) * stride.value,
                   (array->count - index.value - amount.value) * stride.value);
        array->count -= amount.value;
        tag.text = fsarray_tag;
        bytes.value = array->count * stride.value;
        array->buffer.bytes = array_allocator->methods->resize(
            array_allocator, array->buffer, bytes, tag);
    }
}
