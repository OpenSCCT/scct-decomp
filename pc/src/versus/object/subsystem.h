// subsystem.h -- USubsystem, a part of the engine that is updated every frame
#ifndef VERSUS_OBJECT_SUBSYSTEM_H
#define VERSUS_OBJECT_SUBSYSTEM_H

#include "object.h"

// Core.Subsystem: 0x28 bytes, 23 virtual functions. Its destructor at 0xcac0 stores one vtable.
class USubsystem : public UObject {
public:
    USubsystem();                   // subsystem_construct.h

    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

#endif
