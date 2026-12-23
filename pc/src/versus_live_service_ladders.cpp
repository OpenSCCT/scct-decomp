// versus_live_service_ladders.cpp -- USXBoxLiveRef natives for ladders and match results
#include "versus_build.h"
#include "versus_live_service_text.h"
#include "versus_unreal_script.h"
#include "versus_live_service.h"

// An out parameter: Var points at the script variable, or at a local when the expression was not
// a variable. The variable's owner hears that a network client may need the new value.
#define P_GET_REF(Type, Var) \
    GPropAddr = 0; Stack.Step(Stack.Object, &Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : &Var##T
#undef P_GET_INT_REF
#define P_GET_INT_REF(Var) INT Var##T = 0; P_GET_REF(INT, Var)
#define P_GET_LADDER_INFOS(Var) TArray<FGsLadderInfo> Var##T; P_GET_REF(TArray<FGsLadderInfo>, Var)

// USXBoxLiveRef::execGetResultTeamInfo
void USXBoxLiveRef::execGetResultTeamInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_INT(Index);
    P_GET_INT_REF(PrevScore);
    P_GET_INT_REF(Score);
    P_GET_INT_REF(PrevLevel);
    P_GET_INT_REF(Level);
    P_FINISH;
    *(INT *)Result = unk_3923c0->Matchmaking->GetResultTeamInfo(Index, *PrevScore, *Score, *PrevLevel,
                                                           *Level);
}

// USXBoxLiveRef::execLadderSta_GetPlayersInfo
void USXBoxLiveRef::execLadderSta_GetPlayersInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_LADDER_INFOS(LadderInfos);
    P_FINISH;
    unk_3923c0->Matchmaking->LadderSta_GetPlayersInfo(*LadderInfos);
}

// USXBoxLiveRef::execLadderSta_GetNumBlockInfo
void USXBoxLiveRef::execLadderSta_GetNumBlockInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_LADDER_INFOS(LadderInfos);
    P_GET_INT(Rank);
    P_GET_INT(NbPlayers);
    P_FINISH;
    unk_3923c0->Matchmaking->LadderSta_GetNumBlockInfo(*LadderInfos, Rank, NbPlayers);
}

// USXBoxLiveRef::execLadderSta_GetPlayerBlockInfo
void USXBoxLiveRef::execLadderSta_GetPlayerBlockInfo(FFrame &Stack, RESULT_DECL)
{
    P_GET_LADDER_INFOS(LadderInfos);
    P_GET_STR(Name);
    P_GET_INT(NbPlayers);
    P_FINISH;
    unk_3923c0->Matchmaking->LadderSta_GetPlayerBlockInfo(*LadderInfos, *Name, NbPlayers);
}
