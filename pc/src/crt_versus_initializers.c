/* crt_versus_initializers.c -- run-time type initializers, terminators and floating-point set-up */
typedef void (__cdecl *Initializer)(void);

extern Initializer __xi_rtti_begin[];
extern Initializer __xi_rtti_end[];
extern Initializer __xt_rtti_begin[];
extern Initializer __xt_rtti_end[];
extern unsigned int __cdecl _controlfp(unsigned int value, unsigned int mask);

/* _RTC_Initialize: runs the initializer table; a routine that raises an exception is skipped. */
void __cdecl _RTC_Initialize(void) {
    Initializer *entry;

    for (entry = __xi_rtti_begin; entry < __xi_rtti_end; entry++) {
        __try {
            if (*entry) {
                (*entry)();
            }
        } __except (1) {
        }
    }
}

/* _RTC_Terminate: the same for the terminator table. */
void __cdecl _RTC_Terminate(void) {
    Initializer *entry;

    for (entry = __xt_rtti_begin; entry < __xt_rtti_end; entry++) {
        __try {
            if (*entry) {
                (*entry)();
            }
        } __except (1) {
        }
    }
}

/* _setdefaultprecision: selects 53-bit floating-point precision. */
void __cdecl _setdefaultprecision(void) {
    _controlfp(0x10000, 0x30000);
}
