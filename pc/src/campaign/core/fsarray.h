#include "../../campaign_array_resize_abi.h"

/* The C view of FSArray, whose definition is in containers.h. */
struct RawFSArray { struct ArrayBuffer buffer; int count; };
union Stride { int bytes; float stack_word; };
/* Carries an integer stride on the x86 member-call stack. */
void __fastcall resize_fsarray(struct RawFSArray *array, struct ArraySize stride);
