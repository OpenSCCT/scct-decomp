// versus_level_serialize.cpp -- ULevel::Serialize, loads and saves a level
#include "versus_level_serialize_layout.h"

// ULevel::Serialize
void ULevel::Serialize(FArchive &Ar)
{
    ULevelBase::Serialize(Ar);
    FLOAT Time = (FLOAT)TimeSeconds;
    if (Ar.Ver() < 150) {
        Ar << (UObject *&)Model;
        if (Ar.IsLoading() && GPlatformInfo->bCooking > 0) {
            switch (GPlatformInfo->TargetPlatform) {
            case 1:
                bPCModel = 1;
                PCModel = Model;
                break;
            case 2:
            case 3:
                bConsoleModel = 1;
                ConsoleModel = Model;
                break;
            }
        }
    } else if (Ar.IsLoading()) {
        Ar << bPCModel;
        if (bPCModel)
            Ar << (UObject *&)PCModel;
        Ar << bConsoleModel;
        if (bConsoleModel)
            Ar << (UObject *&)ConsoleModel;
        Model = bPCModel ? PCModel : ConsoleModel;
        if (GPlatformInfo->bCooking > 0) {
            switch (GPlatformInfo->TargetPlatform) {
            case 1:
                Model = bPCModel ? PCModel : ConsoleModel;
                break;
            case 2:
            case 3:
                Model = bConsoleModel ? ConsoleModel : PCModel;
                break;
            }
        }
    } else if (GPlatformInfo->bCooking > 0) {
        Ar << bPCModel;
        if (bPCModel)
            Ar << (UObject *&)PCModel;
        Ar << bConsoleModel;
        if (bConsoleModel)
            Ar << (UObject *&)ConsoleModel;
    } else {
        bPCModel = 1;
        Ar << bPCModel;
        Ar << (UObject *&)Model;
        Ar << bConsoleModel;
        bPCModel = 0;
    }
    Ar << Time;
    Ar << (UObject *&)FirstDeleted;
    for (INT i = 0; i < 16; i++)
        Ar << unk_150[i];
    if (Ar.Ver() > 62)
        Ar << TravelInfo;
    else if (Ar.Ver() >= 61) {
        TArray<FString> Names;
        TArray<FString> Items;
        Ar << Names << Items;
        TravelInfo = FStringMap();
        for (INT i = 0; i < Names.Num(); i++)
            TravelInfo.Set(*Names(i), *Items(i));
    }
    if (Model && !Ar.IsTrans())
        Ar.Preload((UObject *)Model);
    if (Ar.Ver() > 123)
        Ar << GeometricIndex;
}
