/* callback_slots.c -- virtual methods of the ubi.com callback classes that
   forward to an optional function pointer.

   The class names come from the run-time type information of the retail image. Each method
   listed here loads a function pointer stored in its object and, when one is set, jumps to it
   with the caller's own arguments; with no pointer set it returns. The pointers are __stdcall
   functions taking the method's arguments without the object. Members are
   given by their offset and methods by their vtable slot. */

typedef void (__stdcall *UbiCallbackArgs0)(void);
typedef void (__stdcall *UbiCallbackArgs1)(unsigned int);
typedef void (__stdcall *UbiCallbackArgs2)(unsigned int, unsigned int);
typedef void (__stdcall *UbiCallbackArgs3)(unsigned int, unsigned int, unsigned int);
typedef void (__stdcall *UbiCallbackArgs5)(unsigned int, unsigned int, unsigned int, unsigned int,
                                           unsigned int);
typedef void (__stdcall *UbiCallbackArgs6)(unsigned int, unsigned int, unsigned int, unsigned int,
                                           unsigned int, unsigned int);

/* What the callback classes have in common: a row of pointers behind the vtable, most of which hold
   a function or 0. The classes themselves lie in ubi_callbacks.h. */
struct CallbackObject
{
    const void *members[0x2c];
};

/*
================
clFriendsCB_slot_3_r60fbb0

Slot 3 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x14, if one is set.
================
*/
void __fastcall clFriendsCB_slot_3_r60fbb0(struct CallbackObject *self, int unused,
                                           unsigned int arg1, unsigned int arg2)
{
    if (self->members[0x14 / 4])
        ((UbiCallbackArgs2)self->members[0x14 / 4])(arg1, arg2);
}

/*
================
clFriendsCB_slot_4_r60fbc0

Slot 4 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x18, if one is set.
================
*/
void __fastcall clFriendsCB_slot_4_r60fbc0(struct CallbackObject *self, int unused,
                                           unsigned int arg1, unsigned int arg2)
{
    if (self->members[0x18 / 4])
        ((UbiCallbackArgs2)self->members[0x18 / 4])(arg1, arg2);
}

/*
================
clFriendsCB_slot_5_r60fbd0

Slot 5 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x1c, if one is set.
================
*/
void __fastcall clFriendsCB_slot_5_r60fbd0(struct CallbackObject *self, int unused,
                                           unsigned int arg1)
{
    if (self->members[0x1c / 4])
        ((UbiCallbackArgs1)self->members[0x1c / 4])(arg1);
}

/*
================
clFriendsCB_slot_6_r60fbe0

Slot 6 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x20, if one is set.
================
*/
void __fastcall clFriendsCB_slot_6_r60fbe0(struct CallbackObject *self, int unused,
                                           unsigned int arg1)
{
    if (self->members[0x20 / 4])
        ((UbiCallbackArgs1)self->members[0x20 / 4])(arg1);
}

/*
================
clFriendsCB_slot_7_r60fbf0

Slot 7 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x24, if one is set.
================
*/
void __fastcall clFriendsCB_slot_7_r60fbf0(struct CallbackObject *self, int unused,
                                           unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x24 / 4])
        ((UbiCallbackArgs3)self->members[0x24 / 4])(arg1, arg2, arg3);
}

/*
================
clFriendsCB_slot_9_r60fc20

Slot 9 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x2c, if one is set.
================
*/
void __fastcall clFriendsCB_slot_9_r60fc20(struct CallbackObject *self, int unused,
                                           unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x2c / 4])
        ((UbiCallbackArgs3)self->members[0x2c / 4])(arg1, arg2, arg3);
}

/*
================
clFriendsCB_slot_13_r60fc90

Slot 13 of the clFriendsCB vtable at VA 0x11154c64.
Calls the function pointer at offset 0x3c, if one is set.
================
*/
void __fastcall clFriendsCB_slot_13_r60fc90(struct CallbackObject *self, int unused,
                                            unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                            unsigned int arg4, unsigned int arg5, unsigned int arg6)
{
    if (self->members[0x3c / 4])
        ((UbiCallbackArgs6)self->members[0x3c / 4])(arg1, arg2, arg3, arg4, arg5, arg6);
}

/*
================
clLoginCB_slot_4_r60ff10

Slot 4 of the clLoginCB vtable at VA 0x11154cc4.
Calls the function pointer at offset 0x18, if one is set.
================
*/
void __fastcall clLoginCB_slot_4_r60ff10(struct CallbackObject *self, int unused,
                                         unsigned int arg1, unsigned int arg2)
{
    if (self->members[0x18 / 4])
        ((UbiCallbackArgs2)self->members[0x18 / 4])(arg1, arg2);
}

/*
================
clLoginCB_slot_5_r60ff20

Slot 5 of the clLoginCB vtable at VA 0x11154cc4.
Calls the function pointer at offset 0x1c, if one is set.
================
*/
void __fastcall clLoginCB_slot_5_r60ff20(struct CallbackObject *self)
{
    if (self->members[0x1c / 4])
        ((UbiCallbackArgs0)self->members[0x1c / 4])();
}

/*
================
clPersistentCB_slot_1_r61dba0

Slot 1 of the clPersistentCB vtable at VA 0x11154e10.
Calls the function pointer at offset 0xc, if one is set.
================
*/
void __fastcall clPersistentCB_slot_1_r61dba0(struct CallbackObject *self)
{
    if (self->members[0xc / 4])
        ((UbiCallbackArgs0)self->members[0xc / 4])();
}

/*
================
clLobbyCB_slot_1_r61dd90

Slot 1 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0xc, if one is set.
================
*/
void __fastcall clLobbyCB_slot_1_r61dd90(struct CallbackObject *self, int unused,
                                           unsigned int arg1)
{
    if (self->members[0xc / 4])
        ((UbiCallbackArgs1)self->members[0xc / 4])(arg1);
}

/*
================
clLobbyCB_slot_2_r61dda0

Slot 2 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x10, if one is set.
================
*/
void __fastcall clLobbyCB_slot_2_r61dda0(struct CallbackObject *self)
{
    if (self->members[0x10 / 4])
        ((UbiCallbackArgs0)self->members[0x10 / 4])();
}

/*
================
clLobbyCB_slot_13_r61def0

Slot 13 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x38, if one is set.
================
*/
void __fastcall clLobbyCB_slot_13_r61def0(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x38 / 4])
        ((UbiCallbackArgs3)self->members[0x38 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_11_r61df00

Slot 11 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x3c, if one is set.
================
*/
void __fastcall clLobbyCB_slot_11_r61df00(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2)
{
    if (self->members[0x3c / 4])
        ((UbiCallbackArgs2)self->members[0x3c / 4])(arg1, arg2);
}

/*
================
clLobbyCB_slot_16_r61df30

Slot 16 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x44, if one is set.
================
*/
void __fastcall clLobbyCB_slot_16_r61df30(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3,
                                          unsigned int arg4, unsigned int arg5)
{
    if (self->members[0x44 / 4])
        ((UbiCallbackArgs5)self->members[0x44 / 4])(arg1, arg2, arg3, arg4, arg5);
}

/*
================
clLobbyCB_slot_18_r61dfa0

Slot 18 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x54, if one is set.
================
*/
void __fastcall clLobbyCB_slot_18_r61dfa0(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x54 / 4])
        ((UbiCallbackArgs3)self->members[0x54 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_23_r61e010

Slot 23 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x64, if one is set.
================
*/
void __fastcall clLobbyCB_slot_23_r61e010(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x64 / 4])
        ((UbiCallbackArgs3)self->members[0x64 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_24_r61e020

Slot 24 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x68, if one is set.
================
*/
void __fastcall clLobbyCB_slot_24_r61e020(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x68 / 4])
        ((UbiCallbackArgs3)self->members[0x68 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_35_r61e170

Slot 35 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x94, if one is set.
================
*/
void __fastcall clLobbyCB_slot_35_r61e170(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x94 / 4])
        ((UbiCallbackArgs3)self->members[0x94 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_36_r61e180

Slot 36 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x98, if one is set.
================
*/
void __fastcall clLobbyCB_slot_36_r61e180(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0x98 / 4])
        ((UbiCallbackArgs3)self->members[0x98 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_37_r61e190

Slot 37 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0x9c, if one is set.
================
*/
void __fastcall clLobbyCB_slot_37_r61e190(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2)
{
    if (self->members[0x9c / 4])
        ((UbiCallbackArgs2)self->members[0x9c / 4])(arg1, arg2);
}

/*
================
clLobbyCB_slot_38_r61e1a0

Slot 38 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0xa0, if one is set.
================
*/
void __fastcall clLobbyCB_slot_38_r61e1a0(struct CallbackObject *self, int unused,
                                           unsigned int arg1)
{
    if (self->members[0xa0 / 4])
        ((UbiCallbackArgs1)self->members[0xa0 / 4])(arg1);
}

/*
================
clLobbyCB_slot_40_r61e1d0

Slot 40 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0xa8, if one is set.
================
*/
void __fastcall clLobbyCB_slot_40_r61e1d0(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0xa8 / 4])
        ((UbiCallbackArgs3)self->members[0xa8 / 4])(arg1, arg2, arg3);
}

/*
================
clLobbyCB_slot_41_r61e1e0

Slot 41 of the clLobbyCB vtable at VA 0x11154e44.
Calls the function pointer at offset 0xac, if one is set.
================
*/
void __fastcall clLobbyCB_slot_41_r61e1e0(struct CallbackObject *self, int unused,
                                          unsigned int arg1, unsigned int arg2, unsigned int arg3)
{
    if (self->members[0xac / 4])
        ((UbiCallbackArgs3)self->members[0xac / 4])(arg1, arg2, arg3);
}
