// manager.h -- the window manager of the Window package (Versus)
#ifndef VERSUS_WINDOW_MANAGER_H
#define VERSUS_WINDOW_MANAGER_H

#include "../object/subsystem.h"

class FArchive;

// Window.WindowManager: 0x28 bytes, 23 virtual functions. The includer brings UObject and UClass.
class UWindowManager : public USubsystem {
public:
    UWindowManager();
    void *operator new(unsigned int, UObject *Outer = UObject::GetTransientPackage(),
                       FName Name = NAME_None, DWORD Flags = 0)
    {
        return StaticAllocateObject(&PrivateStaticClass, Outer, Name, Flags);
    }
    virtual ~UWindowManager();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual void Tick(FLOAT DeltaTime);

    static UClass PrivateStaticClass;
    static void InternalConstructor(void *Storage);
};

#endif
