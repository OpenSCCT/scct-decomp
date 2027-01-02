// game_flow_views.h -- the base of the game's flow for its constructor and destructor
#ifndef CAMPAIGN_LAUNCH_GAME_FLOW_VIEWS_H
#define CAMPAIGN_LAUNCH_GAME_FLOW_VIEWS_H

#include "../../unreal_types.h"

// VIEW: part of TArray, to be joined with core/containers.h
template<class T> class TArray {
public:
    TArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~TArray();

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

// VIEW: part of FString, to be joined with core/containers.h
class FString {
public:
    FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
    ~FString();                 // 0xba70

    void *Data;                 // 0x00
    INT ArrayNum;               // 0x04
    INT ArrayMax;               // 0x08
};

struct FKeptVariable;

class UViewport;

// VIEW: part of UClient, to be joined with engine/client.h
class UClient {
public:
    INT unk_0[11];
    UViewport **Viewports;              // 0x2c
    INT ViewportCount;                  // 0x30
};

// VIEW: part of UEngine, to be joined with engine/engine.h
class UEngine {
public:
    INT unk_0[17];
    UClient *Client;                    // 0x44
};

// VIEW: part of FKeptVariables, to be joined with engine/game_flow_screens.h
class FKeptVariables {
public:
    void *Owner;                        // 0x00
    TArray<FKeptVariable> Values;       // 0x04
    BYTE Saved[0x78];                   // 0x10
};

// VIEW: part of FGameFlowBase, to be joined with engine/game_flow_screens.h
class FGameFlowBase {
public:
    FGameFlowBase();                                        // 0x1c7c0
    virtual ~FGameFlowBase();                               // 0x1c960
    virtual void Exit();                                    // 1, 0x1754c0
    virtual void Reset(UBOOL bAll);                         // 2, 0x1754f0
    UViewport *GetViewport();                               // slot 18, 0x1c930

    UEngine        *Engine;             // 0x04
    INT             unk_8;
    INT             unk_c;
    FKeptVariables  Kept;               // 0x10
    INT             unk_98[7];          // 0x98
    FString         unk_b4;
    INT             unk_c0[2];
    FString         URL;                // 0xc8
    INT             unk_d4;
    UViewport      *Viewport;           // 0xd8
    INT             unk_dc[3];          // 0xdc
    INT             FramesLeft;         // 0xe8
    BYTE            unk_ec;
    UBOOL           bExited;            // 0xf0
};

#endif // CAMPAIGN_LAUNCH_GAME_FLOW_VIEWS_H
