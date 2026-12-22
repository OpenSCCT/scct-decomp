// versus_uobject_error_shutdown.cpp -- shut every object down after a fatal error
#include "versus_core_object.h"

// UObject::ConditionalShutdownAfterError
__declspec(noinline) void UObject::ConditionalShutdownAfterError()
{
    if (!(ObjectFlags & RF_ErrorShutdown)) {
        ObjectFlags |= RF_ErrorShutdown;
        try {
            ShutdownAfterError();
        } catch (...) {
        }
    }
}

// UObject::StaticShutdownAfterError
void UObject::StaticShutdownAfterError()
{
    if (GObjInitialized) {
        static UBOOL bShutdown = 0;
        if (bShutdown)
            return;
        bShutdown = 1;
        try {
            for (INT i = 0; i < GObjObjects.Num(); i++)
                if (GObjObjects(i))
                    GObjObjects(i)->ConditionalShutdownAfterError();
        } catch (...) {
        }
    }
}
