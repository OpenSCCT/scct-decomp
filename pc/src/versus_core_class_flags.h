// versus_core_class_flags.h -- the class flags that tell at once whether a class descends from another
#ifndef VERSUS_CORE_CLASS_FLAGS_H
#define VERSUS_CORE_CLASS_FLAGS_H

// The values are the bits that the executable tests in UClass::ClassFlags; the names are inferred.
enum {
    CLASS_IsAUProperty = 0x8000,
    CLASS_IsAUBoolProperty = 0x20000,
    CLASS_IsAUState = 0x40000,
    CLASS_IsAUFunction = 0x80000
};

#endif
