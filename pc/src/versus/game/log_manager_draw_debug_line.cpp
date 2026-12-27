// w4_item_0038.cpp -- Versus RVA 0x12a420-0x12a65d: AActor and ASLogManager script natives

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/file_manager.h"
#include "../math/core_math.h"
#include "../core/containers.h"

enum { CPF_Config = 0x4000 };
enum EFileWrite { FILEWRITE_EvenIfReadOnly = 0x04, FILEWRITE_Append = 0x10 };


#include "../core/archive.h"
#include "../object/object.h"
#include "../actor/placed_actors.h"
#include "../script/frame.h"

class UClass;

#define P_GET_BYTE(Var) BYTE Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STR(Var) FString Var; Stack.Step(Stack.Object, &Var)
#define P_GET_VECTOR(Var) FVector Var; Stack.Step(Stack.Object, &Var)
#define P_FINISH Stack.Code++

// Retail global FString at 0x10cb785c (inferred name from execSetGlobalId / execGetGlobalId).
extern FString GGlobalId;

// AActor::execDrawDebugLine (RVA 0x12a420)
void AActor::execDrawDebugLine(FFrame &Stack, RESULT_DECL)
{
    P_GET_VECTOR(LineStart);
    P_GET_VECTOR(LineEnd);
    P_GET_BYTE(R);
    P_GET_BYTE(G);
    P_GET_BYTE(B);
    P_FINISH;
}

// AActor::execSetGlobalId (RVA 0x12a4d0)
void AActor::execSetGlobalId(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Id);
    P_FINISH;
    GGlobalId = Id;
}

// AActor::execGetGlobalId (RVA 0x12a550)
void AActor::execGetGlobalId(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    *(FString *)Result = GGlobalId;
}

// ASLogManager::execSaveTagLog (RVA 0x12a570)
void ASLogManager::execSaveTagLog(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (bLogEnabled)
        SaveConfig(CPF_Config, *LogFileName, 1);
}

// ASLogManager::execLoadTagLog (RVA 0x12a5c0)
void ASLogManager::execLoadTagLog(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (bLogEnabled)
        LoadConfig(0, GetClass(), *LogFileName);
}

// ASLogManager::execOpenEventLog (RVA 0x12a610)
void ASLogManager::execOpenEventLog(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (bLogEnabled)
        iEventPnt = GFileManager->CreateFileWriter(*EventFileName,
                                                    FILEWRITE_EvenIfReadOnly | FILEWRITE_Append,
                                                    GNull, 0);
}

// ASLogManager::execCloseEventLog
void ASLogManager::execCloseEventLog(FFrame &Stack, RESULT_DECL)
{
    P_FINISH;
    if (bLogEnabled) {
        if (iEventPnt)
            delete iEventPnt;
        iEventPnt = 0;
    }
}
