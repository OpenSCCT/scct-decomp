// property_record.h -- the record of three texts that a property item keeps (Versus)
#ifndef VERSUS_OBJECT_PROPERTY_RECORD_H
#define VERSUS_OBJECT_PROPERTY_RECORD_H

// The includer brings FString. The names are placeholders after the destructor's address.

struct UnnamedRecord_6200 {
    FString A;                          // 0x00
    FString B;                          // 0x0c
    FString C;                          // 0x18
    DWORD D;                            // 0x24
    DWORD E;                            // 0x28

    ~UnnamedRecord_6200();              // 0x6200; the copy constructor at 0x6260 is the compiler's
};

#endif
