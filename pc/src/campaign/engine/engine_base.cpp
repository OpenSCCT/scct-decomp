// engine_base.cpp -- UEngine, the part of the engine that the game and the editor share
#include "engine.h"
#include "client.h"
#include "viewport.h"
#include "../core/mem_cache.h"
#include "../object/property.h"

// UEngine::Flush
//
// Empties the memory cache and lets the client empty those of its viewports.
void UEngine::Flush(UBOOL bAllowPrecache)
{
    GCache.Flush();
    if (Client)
        Client->Flush(bAllowPrecache);
}

// UEngine::UpdateGamma
void UEngine::UpdateGamma()
{
    if (Client)
        Client->UpdateGamma();
}

// UEngine::RestoreGamma
void UEngine::RestoreGamma()
{
    if (Client)
        Client->RestoreGamma();
}

// UEngine::StaticConstructor
//
// Declares the settings that are read from the configuration files.
void UEngine::StaticConstructor()
{
    new (GetClass(), L"CacheSizeMegs", RF_Public)
        UIntProperty(CPP_PROPERTY(CacheSizeMegs), L"Settings", CPF_Config);
    new (GetClass(), L"UseSound", RF_Public)
        UBoolProperty(CPP_PROPERTY(UseSound), L"Settings", CPF_Config);
    CurrentTickRate = 0.0f;
}

// UEngine::GetCurrentViewport
//
// Returns the viewport that has the focus. Without one the client answers.
UViewport *UEngine::GetCurrentViewport()
{
    for (INT i = 0; i < Client->Viewports.Num(); i++)
        if (Client->Viewports(i)->bCurrent)
            return Client->Viewports(i);
    return Client->GetCurrentViewport();
}

// UEngine::VirtualSlot41
INT UEngine::VirtualSlot41()
{
    return 0;
}

// UEngine::VirtualSlot44
INT UEngine::VirtualSlot44()
{
    return 0;
}

// UEngine::VirtualSlot45
void UEngine::VirtualSlot45(const FVector &Place)
{
}

// UEngine::VirtualSlot46
void UEngine::VirtualSlot46(INT Option)
{
}

// UEngine::EdGetCursor
INT UEngine::EdGetCursor(UViewport *Viewport)
{
    return 0;
}

// UEngine::VirtualSlot48
INT UEngine::VirtualSlot48()
{
    return 0;
}

// UEngine::KeepsCursorFree
UBOOL UEngine::KeepsCursorFree(UViewport *Viewport)
{
    return 0;
}

// UEngine::VirtualSlot50
void UEngine::VirtualSlot50(INT Option1, INT Option2, INT Option3)
{
}
