/* crt_array_iterators.cpp -- construction and destruction of arrays with exception safety */

struct EXCEPTION_RECORD {
    unsigned long ExceptionCode;
};

struct EXCEPTION_POINTERS {
    EXCEPTION_RECORD *ExceptionRecord;
    void *ContextRecord;
};

/* Stands for the element type, which the compiler never names here. */
class __single_inheritance Element;
typedef void (Element::*ElementFunction)();

extern "C" void *__cdecl _exception_info(void);
__declspec(noreturn) void __cdecl terminate(void);

/* ArrayUnwindFilter: a C++ exception thrown while unwinding ends the program. */
__forceinline int ArrayUnwindFilter(EXCEPTION_POINTERS *pointers)
{
    EXCEPTION_RECORD *record = pointers->ExceptionRecord;

    switch (record->ExceptionCode) {
    case 0xE06D7363:
        terminate();
    default:
        return 0;
    }
}

/* __ArrayUnwind: destroys the elements that were built, last one first. */
void __stdcall __ArrayUnwind(void *pointer, unsigned int size, int count, ElementFunction destroy)
{
    __try {
        while (--count >= 0) {
            pointer = (char *)pointer - size;
            (static_cast<Element *>(pointer)->*destroy)();
        }
    } __except (ArrayUnwindFilter((EXCEPTION_POINTERS *)_exception_info())) {
    }
}

/* `eh vector destructor iterator' */
void __stdcall __ehvec_dtor(void *pointer, unsigned int size, int count, ElementFunction destroy)
{
    int success = 0;

    pointer = (char *)pointer + size * count;
    __try {
        while (--count >= 0) {
            pointer = (char *)pointer - size;
            (static_cast<Element *>(pointer)->*destroy)();
        }
        success = 1;
    } __finally {
        if (!success) {
            __ArrayUnwind(pointer, size, count, destroy);
        }
    }
}

/* `eh vector constructor iterator' */
void __stdcall __ehvec_ctor(void *pointer, unsigned int size, int count,
                            ElementFunction construct, ElementFunction destroy)
{
    int i;
    int success = 0;

    __try {
        for (i = 0; i < count; i++) {
            (static_cast<Element *>(pointer)->*construct)();
            pointer = (char *)pointer + size;
        }
        success = 1;
    } __finally {
        if (!success) {
            __ArrayUnwind(pointer, size, i, destroy);
        }
    }
}
