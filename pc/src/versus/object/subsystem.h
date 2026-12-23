// subsystem.h -- USubsystem, an object that is updated every frame (Versus)
#ifndef VERSUS_OBJECT_SUBSYSTEM_H
#define VERSUS_OBJECT_SUBSYSTEM_H

// The includer brings UObject.

class UClass;

// Core.Subsystem: 0x28 bytes, 23 virtual functions. Its destructor at 0xcac0 stores one vtable.
class USubsystem : public UObject {
public:
    virtual ~USubsystem();
    virtual void Tick(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
};

#endif
