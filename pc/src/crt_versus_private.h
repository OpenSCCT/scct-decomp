/* crt_versus_private.h -- the tables and settings that the start-up code of the C runtime shares */
#ifndef CRT_VERSUS_PRIVATE_H
#define CRT_VERSUS_PRIVATE_H

typedef void (__cdecl *Initializer)(void);
typedef void (__cdecl *ExitCallback)(void);

/* The table of exit callbacks: -1 when the program uses the one of the shared runtime. */
extern ExitCallback *__onexitbegin;
extern ExitCallback *__onexitend;

/* Initializers of C and C++ objects, which the linker gathers. */
extern Initializer __xi_a[];
extern Initializer __xi_z[];
extern Initializer __xc_a[];
extern Initializer __xc_z[];

/* Initializers and terminators of the run-time checks. */
extern Initializer __xi_rtti_begin[];
extern Initializer __xi_rtti_end[];
extern Initializer __xt_rtti_begin[];
extern Initializer __xt_rtti_end[];

extern int _fmode;
extern int _commode;
extern int _dowildcard;
extern int _newmode;
extern int __defaultmatherr;
extern int _adjust_fdiv_copy;
extern unsigned long __security_cookie;

/* Imported from the shared runtime. */
__declspec(dllimport) extern int _adjust_fdiv;
__declspec(dllimport) extern unsigned char *_acmdln;
extern ExitCallback (__cdecl *_imp___onexit)(ExitCallback callback);

#endif
