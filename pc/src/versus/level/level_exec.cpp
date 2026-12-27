// level_exec.cpp -- ULevel::Exec, the level's console commands

#include "level_exec_layout.h"
#include "../service/travel_globals.h"
#define appStrfind   appStrfind_ParseUBOOL
#define Parse        Parse_ParseUBOOL
#define Driver_12480 Driver_ParseUBOOL
#include "../core/parse_ubool.cpp"

// The two attackers and the two defenders that FKM SP places. Names invented.

// ULevel::Exec
UBOOL ULevel::Exec(const TCHAR *Cmd, FOutputDevice &Ar)
{
    if (NetDriver && NetDriver->Exec(Cmd, Ar))
        return 1;
    if (ParseCommand(&Cmd, L"FKM")) {
        if (ParseCommand(&Cmd, L"SP")) {
            UClass *AttackerClass = Cast<UClass>(UObject::StaticFindObject(
                UClass::StaticClass(), ANY_PACKAGE, L"SBase.SPawnAttaque_1Mesh", 0));
            UClass *DefenderClass = Cast<UClass>(UObject::StaticFindObject(
                UClass::StaticClass(), ANY_PACKAGE, L"SBase.SPawnDefense_1Mesh", 0));
            UClass *ControllerClass = Cast<UClass>(UObject::StaticFindObject(
                UClass::StaticClass(), ANY_PACKAGE, L"SBase.SPlayerController", 0));
            FVector StartLocation(0.f, 0.f, 0.f);
            FRotator StartRotation(0, 0, 0);
            for (INT i = 0; i < Actors.Num(); i++) {
                if (Actors(i) && Actors(i)->IsA(APlayerStart::StaticClass())) {
                    StartLocation = Actors(i)->Location;
                    StartRotation = Actors(i)->Rotation;
                    break;
                }
            }
            if (ParseCommand(&Cmd, L"A1") && !GAttacker1) {
                GAttacker1 = SpawnActor(AttackerClass, NAME_None, StartLocation, StartRotation,
                                        0, 1, 0, 0, 0);
                Cast<APawn>(GAttacker1)->Controller = Cast<AController>(SpawnActor(
                    ControllerClass, NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0, 0));
            }
            if (ParseCommand(&Cmd, L"A2") && !GAttacker2) {
                GAttacker2 = SpawnActor(AttackerClass, NAME_None, StartLocation, StartRotation,
                                        0, 1, 0, 0, 0);
                Cast<APawn>(GAttacker2)->Controller = Cast<AController>(SpawnActor(
                    ControllerClass, NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0, 0));
            }
            if (ParseCommand(&Cmd, L"D1") && !GDefender1) {
                GDefender1 = SpawnActor(DefenderClass, NAME_None, StartLocation, StartRotation,
                                        0, 1, 0, 0, 0);
                Cast<APawn>(GDefender1)->Controller = Cast<AController>(SpawnActor(
                    ControllerClass, NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0, 0));
            }
            if (ParseCommand(&Cmd, L"D2") && !GDefender2) {
                GDefender2 = SpawnActor(DefenderClass, NAME_None, StartLocation, StartRotation,
                                        0, 1, 0, 0, 0);
                Cast<APawn>(GDefender2)->Controller = Cast<AController>(SpawnActor(
                    ControllerClass, NAME_None, GMath_Zero, FRotator(0, 0, 0), 0, 0, 0, 0, 0));
            }
        } else if (ParseCommand(&Cmd, L"MV")) {
            FVector Center(0.f, 0.f, 0.f);
            for (INT i = 0; i < Actors.Num(); i++) {
                AActor *Actor = Actors(i);
                if (Actor && IsController(Actor)) {
                    AController *Controller = Cast<AController>(Actor);
                    if (Controller->Pawn) {
                        Center = Controller->Pawn->Location;
                        break;
                    }
                }
            }
            if (ParseCommand(&Cmd, L"A1") && GAttacker1)
                FarMoveActor(GAttacker1, Center + FVector(40.f, 0.f, 10.f), 0, 1, 0);
            else if (ParseCommand(&Cmd, L"A2") && GAttacker2)
                FarMoveActor(GAttacker2, Center + FVector(40.f, 0.f, 10.f), 0, 1, 0);
            else if (ParseCommand(&Cmd, L"D1") && GDefender1)
                FarMoveActor(GDefender1, Center + FVector(40.f, 0.f, 10.f), 0, 1, 0);
            else if (ParseCommand(&Cmd, L"D2") && GDefender2)
                FarMoveActor(GDefender2, Center + FVector(40.f, 0.f, 10.f), 0, 1, 0);
            else if (ParseCommand(&Cmd, L"ALL")) {
                if (GAttacker1)
                    FarMoveActor(GAttacker1, Center + FVector(40.f, 0.f, 10.f), 0, 1, 0);
                if (GAttacker2)
                    FarMoveActor(GAttacker2, Center + FVector(0.f, 40.f, 10.f), 0, 1, 0);
                if (GDefender1)
                    FarMoveActor(GDefender1, Center + FVector(-40.f, 0.f, 10.f), 0, 1, 0);
                if (GDefender2)
                    FarMoveActor(GDefender2, Center + FVector(0.f, -40.f, 10.f), 0, 1, 0);
            }
        } else if (ParseCommand(&Cmd, L"RM")) {
            FVector Start(0.f, 0.f, 0.f);
            for (INT i = 0; i < Actors.Num(); i++) {
                if (Actors(i) && Actors(i)->IsA(APlayerStart::StaticClass())) {
                    Start = Actors(i)->Location;
                    break;
                }
            }
            if (ParseCommand(&Cmd, L"A1") && GAttacker1)
                FarMoveActor(GAttacker1, Start, 0, 1, 0);
            if (ParseCommand(&Cmd, L"A2") && GAttacker2)
                FarMoveActor(GAttacker2, Start, 0, 1, 0);
            if (ParseCommand(&Cmd, L"D1") && GDefender1)
                FarMoveActor(GDefender1, Start, 0, 1, 0);
            if (ParseCommand(&Cmd, L"D2") && GDefender2)
                FarMoveActor(GDefender2, Start, 0, 1, 0);
            else if (ParseCommand(&Cmd, L"ALL")) {
                if (GAttacker1)
                    FarMoveActor(GAttacker1, Start, 0, 1, 0);
                if (GAttacker2)
                    FarMoveActor(GAttacker2, Start, 0, 1, 0);
                if (GDefender1)
                    FarMoveActor(GDefender1, Start, 0, 1, 0);
                if (GDefender2)
                    FarMoveActor(GDefender2, Start, 0, 1, 0);
            }
        }
    } else if (ParseCommand(&Cmd, L"SHOWEXTENTLINECHECK")) {
        bShowExtentLineChecks = !bShowExtentLineChecks;
        return 1;
    } else if (ParseCommand(&Cmd, L"SHOWLINECHECK")) {
        bShowLineChecks = !bShowLineChecks;
        return 1;
    } else if (ParseCommand(&Cmd, L"SHOWPOINTCHECK")) {
        bShowPointChecks = !bShowPointChecks;
        return 1;
    } else if (ParseCommand(&Cmd, L"MESHANIMATIONSIZE")) {
        for (TObjectIterator<UMeshAnimation> It; It; ++It) {
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"POLYSSIZE")) {
        INT MaxVertices = 0;
        for (TObjectIterator<UPolys> It; It; ++It) {
            UPolys *Polys = *It;
            for (INT i = 0; i < Polys->Element.Num(); i++)
                if (Polys->Element(i).NumVertices > MaxVertices)
                    MaxVertices = Polys->Element(i).NumVertices;
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"DUMPGEP")) {
        UBOOL bPartitioner;
        UBOOL bData;
        if (ParseUBOOL(Cmd, L"PARTITIONER=", bPartitioner)) {
            if (ParseUBOOL(Cmd, L"DATA=", bData)) {
                FLevelGeometricCanvas Canvas;
                GeometricIndex.Draw(&Canvas, bPartitioner, bData);
            } else {
                Ar.Log(L"Usage: DUMPGEP PARTITIONER=BOOL DATA=BOOL");
            }
        } else {
            Ar.Log(L"Usage: DUMPGEP PARTITIONER=BOOL DATA=BOOL");
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"DUMPMAPTORAW")) {
        FStringOutputDevice Text(L"");
        TCHAR Filename[4096];
        appSprintf(Filename, L"%s.raw", URL.Map);
        appSaveStringToFile(Text, Filename, GFileManager);
        return 1;
    } else if (ParseCommand(&Cmd, L"DUMPALL")) {
        return 1;
    } else if (ParseCommand(&Cmd, L"REMOVEATTACH")) {
        for (INT i = 0; i < Actors.Num(); i++) {
            AActor *Actor = Actors(i);
            if (Actor && Actor->bSelected) {
                Actor->Attached.Empty();
                Actor->Base = 0;
            }
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"REMOVEALLREF")) {
        for (TObjectIterator<AActor> It; It; ++It) {
            AActor *Actor = *It;
            Actor->Attached.Empty();
            Actor->Base = 0;
            Actor->Touching.Empty();
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"TRACKSIZE")) {
        ParseCommand(&Cmd, L"VERBOSE");
        for (TObjectIterator<UMeshAnimation> It; It; ++It) {
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"NETREP")) {
        UBOOL bVerbose = ParseCommand(&Cmd, L"VERBOSE");
        for (TObjectIterator<UClass> It; It; ++It) {
            UClass *Class = *It;
            if (Class->NetFields.Num()) {
                INT Depth = 0;
                for (UClass *Super = Class; Super; Super = Super->GetSuperClass())
                    Depth++;
                for (UClass *Each = Class; Each; Each = Each->GetSuperClass()) {
                    if (Each->NetFields.Num()) {
                        for (INT i = 0; i < Each->NetFields.Num(); i++) {
                            TCHAR Type[32];
                            UField *Field = Each->NetFields(i);
                            UProperty *Property = Cast<UProperty>(Field);
                            UFunction *Function = Cast<UFunction>(Field);
                            if (Property) {
                                if (Cast<UBoolProperty>(Property))
                                    appStrcpy(Type, L"bool");
                                else if (Cast<UByteProperty>(Property))
                                    appStrcpy(Type, L"byte");
                                else if (Cast<UIntProperty>(Property))
                                    appStrcpy(Type, L"int");
                                else if (Cast<UFloatProperty>(Property))
                                    appStrcpy(Type, L"float");
                                else if (Cast<UObjectProperty>(Property))
                                    appStrcpy(Type, L"object");
                                else if (Cast<UClassProperty>(Property))
                                    appStrcpy(Type, L"class");
                                else if (Cast<UNameProperty>(Property))
                                    appStrcpy(Type, L"name");
                                else if (Cast<UStrProperty>(Property))
                                    appStrcpy(Type, L"string");
                                else if (Cast<UFixedArrayProperty>(Property))
                                    appStrcpy(Type, L"fixed array");
                                else if (Cast<UArrayProperty>(Property))
                                    appStrcpy(Type, L"array");
                                else if (Cast<UMapProperty>(Property))
                                    appStrcpy(Type, L"map");
                                else if (Cast<UStructProperty>(Property))
                                    appStrcpy(Type, L"struct");
                                else if (Cast<UDelegateProperty>(Property))
                                    appStrcpy(Type, L"delegate");
                                else
                                    appStrcpy(Type, L"? unknown property type ?");
                            } else if (Function) {
                                appStrcpy(Type, L"function");
                            } else {
                                appStrcpy(Type, L"??????");
                            }
                        }
                    }
                    if (!bVerbose)
                        break;
                }
            }
        }
        return 1;
    } else if (ParseCommand(&Cmd, L"MODELREPLICATIONINFO")) {
        if (ParseCommand(&Cmd, L"LOG")) {
            FArchive *File = GFileManager->CreateFileWriter(L"ModelReplicationInfo.log", 0, GNull,
                                                            0);
            if (File)
                delete File;
        }
        return 1;
    }
    return 0;
}

// Scaffolding for the link, not part of the units.
void Escape(void *);
void Driver_LevelExecCasts(UObject **Objects)
{
#define USE_CAST(T)              \
    Escape(Cast<T>(Objects[0])); \
    Escape(Cast<T>(Objects[1])); \
    Escape(Cast<T>(Objects[2]));
    USE_CAST(AController)
    USE_CAST(UProperty)
    USE_CAST(UFunction)
    USE_CAST(UBoolProperty)
    USE_CAST(UByteProperty)
    USE_CAST(UIntProperty)
    USE_CAST(UFloatProperty)
    USE_CAST(UObjectProperty)
    USE_CAST(UClassProperty)
    USE_CAST(UNameProperty)
    USE_CAST(UStrProperty)
    USE_CAST(UFixedArrayProperty)
    USE_CAST(UArrayProperty)
    USE_CAST(UMapProperty)
    USE_CAST(UStructProperty)
    USE_CAST(UDelegateProperty)
}

template<class T> void UseIterator(T *)
{
    for (TObjectIterator<T> It; It; ++It)
        Escape(*It);
    TObjectIterator<T> Other;
    ++Other;
    Escape(*Other);
}
void Driver_LevelExecIterators()
{
    UseIterator(static_cast<UMeshAnimation *>(0));
    UseIterator(static_cast<UPolys *>(0));
    UseIterator(static_cast<AActor *>(0));
    UseIterator(static_cast<UClass *>(0));
}

typedef UBOOL (ULevel::*LevelExecFunction)(const TCHAR *, FOutputDevice &);
LevelExecFunction Driver_LevelExec() { return &ULevel::Exec; }

// The recorded source as it is. The helpers it shares with other context files get names of
// their own here so that both can take part in one link.

// The link reads the functions below as context. Other sources record them.
