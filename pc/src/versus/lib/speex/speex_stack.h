/* speex_stack.h -- scratch memory of the Speex codec library: a pointer that callers advance */
#ifndef VERSUS_LIB_SPEEX_SPEEX_STACK_H
#define VERSUS_LIB_SPEEX_SPEEX_STACK_H

#define ALIGN(stack, size) ((stack) += ((size) - (long)(stack)) & ((size) - 1))

#define PUSH(stack, size, type) \
    (ALIGN((stack), sizeof(type)), (stack) += ((size) * sizeof(type)), \
     (type *)((stack) - ((size) * sizeof(type))))

#endif
