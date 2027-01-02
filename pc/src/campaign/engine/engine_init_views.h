// engine_init_views.h -- what UEngine::Init uses and no shared header declares yet
#ifndef CAMPAIGN_ENGINE_ENGINE_INIT_VIEWS_H
#define CAMPAIGN_ENGINE_ENGINE_INIT_VIEWS_H

#include "../object/object.h"

#include "../core/mem_stack.h"

class FMemCache;

// VIEW: part of FMemStack, to be joined with core/mem_stack.h
struct FEngineMemory : public FMemStack {
    void Initialize(INT InDefaultChunkSize);            // 0x401c60
};

// VIEW: part of UEPCGameOptions, to be joined with pc_game_options.h: the class object is created
// on first use.
class UEPCGameOptions : public UObject {
public:
    virtual ~UEPCGameOptions();

    BYTE unk_28[0x34 - 0x28];

    DECLARE_LAZY_CLASS_IN(UEPCGameOptions, L"Engine")
};

// The counters behind UEngine::Stats: 0x14 bytes. The tag of its allocation is FStats; the members
// are not known.
struct FEngineStats {
    INT unk_0;
    INT unk_4;
    INT unk_8;
    INT unk_c;
    INT unk_10;

    FEngineStats();                                     // 0x1e6b20
};

extern UEPCGameOptions *GPCGameOptions;                 // 0x111f9f64, the name is invented
// The address of the cache. WinMain keeps that of its last parameter here before. 0x112327dc, the
// name is invented.
extern FMemCache *GCacheAddress;

// Fills five tables of numbers. 0x10d780, the name is a guess
void InitFilterTables();

#endif // CAMPAIGN_ENGINE_ENGINE_INIT_VIEWS_H
