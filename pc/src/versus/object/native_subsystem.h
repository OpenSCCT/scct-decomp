#ifndef VERSUS_OBJECT_NATIVE_SUBSYSTEM_H
#define VERSUS_OBJECT_NATIVE_SUBSYSTEM_H

#include "../build.h"
#include "native_class_init.h"

class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);
};

#endif
