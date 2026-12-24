// cryo_tank.h -- AECryoTank
#ifndef CAMPAIGN_GAME_OBJECTS_CRYO_TANK_H
#define CAMPAIGN_GAME_OBJECTS_CRYO_TANK_H

#include "gameplay_object.h"

class UClass;
class AEGameplayObject;
class AECryoTankSide;
class USound;

enum eCryoColor {
    eCRYOCOLOR_None,
    eCRYOCOLOR_Green,
    eCRYOCOLOR_Red,
    eCRYOCOLOR_Violet,
    eCRYOCOLOR_Blue,
    eCRYOCOLOR_Yellow,
    eCRYOCOLOR_Aqua,
};

enum eBloodType {
    eCRYOBLOOD_TypeA,
    eCRYOBLOOD_TypeB,
    eCRYOBLOOD_TypeO,
};

enum eCryoDiffLevel {
    eCRYODIFF_Easy,
    eCRYODIFF_Medium,
    eCRYODIFF_Hard,
};

enum eCryoSide {
    eCRYOSIDE_A,
    eCRYOSIDE_B,
};

// EchelonIngredient.ECryoTank.stVialInfo: 0x18 bytes
struct FstVialInfo {
    BYTE eVialColor;  // eCryoColor
    FVector VialRelPos;
    INT iRemainingShots;
    AEGameplayObject *VialObject;
};

// EchelonIngredient.ECryoTank.stRecipeInfo: 0xc bytes
struct FstRecipeInfo {
    INT iRecipeMixShot;
    INT iVialShots;
    INT iNbChances;
};

// EchelonIngredient.ECryoTank.stRecipeSequence: 0x4 bytes
struct FstRecipeSequence {
    BYTE eColorA;  // eCryoColor
    BYTE eColorB;  // eCryoColor
    BYTE __Pad0;
    BYTE __Pad1;
};

// EchelonIngredient.ECryoTank.stSteamInfo: 0x18 bytes
struct FstSteamInfo {
    FVector SteamRelPos;
    FRotator SteamRelRot;
};

// EchelonIngredient.ECryoTank: 0x490 bytes, 180 virtual functions
class AECryoTank : public AEGameplayObject {
public:
    BYTE eCryoTankDiffLevel;  // eCryoDiffLevel
    TArrayNoInit<FstSteamInfo> SteamInfos;
    UClass *SteamClass;  // class<Engine.Emitter>
    TArrayNoInit<FstRecipeInfo> RecipeDifficultyInfos;
    FstRecipeInfo CurrentRecipeInfo;
    TArrayNoInit<FstRecipeSequence> CurrentMixture;
    BYTE eAntidoteBlood;  // eBloodType
    TArrayNoInit<FstRecipeSequence> AntidoteRecipe;
    TArrayNoInit<BYTE> ColorsSideA;  // eCryoColor
    TArrayNoInit<BYTE> ColorsSideB;  // eCryoColor
    AECryoTankSide *TankSideA;
    AECryoTankSide *TankSideB;
    AEGameplayObject *TestTube;
    FName FailedPatternID;
    FName FailedLabel;
    FLOAT fMixAllowedDelay;
    FLOAT fResetTime;
    FLOAT fResetLeftTime;
    FLOAT fLiquidRefillTime;
    FLOAT fMixTimeStamp;
    DWORD bBloodInserted : 1;
    DWORD bMixCompleted : 1;
    DWORD bResetting : 1;
    USound *FillSound;
    USound *FinalSound;

    virtual ~AECryoTank() { ConditionalDestroy(); }

    // Replaced functions of the base classes.
    virtual void PostBeginPlay();
    virtual UBOOL Tick(FLOAT DeltaTime, ELevelTick TickType);

    void GenerateAntidote();
    void MainReset();
    void MainMixVial(const eCryoColor &color);
    void ResetAntidote();
    UBOOL IsValidVial(AECryoTankSide *tankSide) const;
    eCryoSide GetColorSide(const eCryoColor &color) const;
    eCryoColor GetRandomColor(const eCryoSide &side) const;

    // Functions that scripts call.
    void execAddAntidoteToNotes(FFrame &Stack, void *const Result);

    DECLARE_LAZY_CLASS_IN(AECryoTank, L"EchelonIngredient")
};

#endif // CAMPAIGN_GAME_OBJECTS_CRYO_TANK_H
