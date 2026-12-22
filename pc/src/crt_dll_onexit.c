/* crt_dll_onexit.c -- exit callback registration for a program that uses the shared C runtime */
typedef void (__cdecl *ExitCallback)(void);

extern ExitCallback *__onexitbegin;
extern ExitCallback *__onexitend;
extern ExitCallback (__cdecl *_imp___onexit)(ExitCallback callback);
extern ExitCallback __cdecl __dllonexit(ExitCallback callback, ExitCallback **begin,
                                        ExitCallback **end);

/* _onexit: uses the module's own table when it has one, the runtime's table otherwise. */
ExitCallback __cdecl _onexit(ExitCallback callback) {
    if (__onexitbegin == (ExitCallback *)-1) {
        return _imp___onexit(callback);
    }
    return __dllonexit(callback, &__onexitbegin, &__onexitend);
}
