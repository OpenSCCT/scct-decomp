// lan_links.h -- the script classes SBase.SLANClientLink and SBase.SLANServerLink and the
// datagrams they exchange on a local network
//
// Member names and offsets come from the retail script package. The packets and the entry of the
// server list are laid out from the natives that fill and read them; their names are invented.
#ifndef VERSUS_GAME_LAN_LAN_LINKS_H
#define VERSUS_GAME_LAN_LAN_LINKS_H

#include "../../build.h"
#include "../../../unreal_types.h"
#include "../../core/memory_allocator.h"
#include "../../object/field_hash.h"
#include "../../core/name.h"
#include "../../core/core_globals.h"
#include "../../object/class_flags.h"
#include "../../core/windows_sockets.h"
#include "../../object/property_globals.h"
#include "../../ubi/ubi_globals.h"
#include "../../object/object.h"
#include "../../core/containers.h"
#include "lan_server.h"
#include "../../core/array_insert.h"
#include "../../core/array_remove.h"
#include "slan_links.h"
#include "../../script/frame.h"
#include "../../object/uclass.h"

// Retail clears the count twice when the client empties its list of servers.
template<class T> inline void TArray<T>::Empty()
{
    ArrayNum = 0;
    if (Data) {
        GMalloc->Free(Data);
        Data = 0;
        ArrayMax = 0;
    }
    ArrayNum = 0;
}

class UFunction;
class UProperty;


// What the last variable expression addressed.

typedef unsigned int   SOCKET;
typedef unsigned short USHORT;
typedef unsigned long  ULONG;

UObject *__stdcall FindFieldInHash(UState *Struct, FFieldHash *Hash, FName InName);

// Finds a field in the object's state, then in its class.
inline UObject *UObject::FindObjectField(FName InName, UBOOL bGlobal)
{
    if (StateFrame && StateFrame->StateNode && !bGlobal) {
        UObject *Found = FindFieldInHash(StateFrame->StateNode, &StateFrame->StateNode->FieldHash, InName);
        if (Found)
            return Found;
    }
    return FindFieldInHash(Class, &Class->FieldHash, InName);
}

inline UFunction *CastFunction(UObject *Found)
{
    return Found && (Found->Class->ClassFlags & CLASS_IsAUFunction) ? (UFunction *)Found : 0;
}

// Finds a function in the object's state, then in its class.
inline UFunction *UObject::FindFunction(FName InName, UBOOL bGlobal)
{
    if (!GIsScriptable)
        return 0;
    return CastFunction(FindObjectField(InName, bGlobal));
}

// Parameter readers of a script native. P_FINISH steps over the end-of-parameters token.
#define P_GET_UBOOL(Var) UBOOL Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_INT(Var) INT Var = 0; Stack.Step(Stack.Object, &Var)
#define P_GET_STRUCT(Type, Var) Type Var; Stack.Step(Stack.Object, &Var)
// An array out parameter: Var points at the script variable, or at a local when the expression was
// not a variable. The variable's owner hears that a network client may need the new value.
#define P_GET_ARRAY_REF(Type, Var, Count) Type Var##T[Count]; \
    GPropAddr = 0; Stack.Step(Stack.Object, Var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    Type *Var = GPropAddr ? (Type *)GPropAddr : Var##T
#define P_FINISH Stack.Code++

struct sockaddr;
enum { INVALID_SOCKET = -1, SOCKET_ERROR = -1, AF_INET = 2 };

extern "C" {
int __stdcall sendto(SOCKET Socket, const char *Buffer, int Length, int Flags, const sockaddr *To,
                     int ToLen);
USHORT __stdcall htons(USHORT Value);
__declspec(dllimport) ULONG __stdcall htonl(ULONG Value);
__declspec(dllimport) int __stdcall WSAGetLastError();
}
const TCHAR *SocketErrorText(INT Code = -1);    // name invented

inline INT AUdpLink::GetPlateFormCPP()
{
    if (debugUseAnonymousPlateform)
        return -1;
    return 1;
}

extern "C" {
__declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *Dest, const TCHAR *Src);
__declspec(dllimport) unsigned int __cdecl wcslen(const TCHAR *Text);
__declspec(dllimport) int __cdecl wcsncmp(const TCHAR *A, const TCHAR *B, unsigned int Count);
__declspec(dllimport) int __cdecl rand();
int __cdecl memcmp(const void *A, const void *B, unsigned int Count);
void *__cdecl memset(void *Dest, int Value, unsigned int Count);
#pragma intrinsic(memcmp, memset)
}

DOUBLE appSeconds();
void appMemcpy(void *Dest, const void *Src, INT Count);

inline TCHAR *appStrcpy(TCHAR *Dest, const TCHAR *Src) { return wcscpy(Dest, Src); }
inline INT appStrlen(const TCHAR *Text) { return wcslen(Text); }
inline INT appStrncmp(const TCHAR *A, const TCHAR *B, INT Count) { return wcsncmp(A, B, Count); }
inline INT appRand() { return rand(); }

template<class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

enum { NONCE_BYTES = 8, LAN_PORT = 7776 };
enum { LAN_ENGINE_VERSION = 0xa7 };

#pragma pack(push, 4)
// What a client broadcasts to find the servers.
struct FLanPing {
    TCHAR  Tag[10];
    INT    NonceSize;
    BYTE   Nonce[NONCE_BYTES];
    DOUBLE SendTime;
};

// What a server answers. A server that stops sends the same packet with only the tag set.
struct FLanServerInfo {
    TCHAR  Tag[10];
    INT    NonceSize;
    BYTE   Nonce[NONCE_BYTES];
    INT    Platform;            // 1, or -1 for an anonymous platform
    INT    MaxPlayers;
    INT    NbPlayers;
    INT    TimeLimit;
    INT    bMatchHasBegun;
    INT    bGamesInARowPlaying;
    TCHAR  LevelName[8];
    TCHAR  LevelPublicName[32];
    TCHAR  PlayerName[16];
    INT    EngineVersion;
    DOUBLE PingSendTime;
    DOUBLE ProcessTime;
    INT    PBEnabled;
    INT    GamePort;
};
#pragma pack(pop)

// Engine.Level, as far as the links use it.
class ULevel {
public:
    BYTE   unk_0[0x190];
    DOUBLE TimeSeconds;             // +0x190
};

struct SLANClientLink_eventEventSLANClientLink_Parms {
    BYTE EventType;
};

struct SLANServerLink_IntReturn_Parms {         // of the events that return a number
    INT ReturnValue;
};

inline void ASLANServerLink::eventrefreshInfos()
{
    ProcessEvent(FindFunctionChecked(NAME_refreshInfos), 0, 0);
}

inline UBOOL ASLANServerLink::eventgetMatchHasBegun()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_getMatchHasBegun), &Parms, 0);
    return Parms.ReturnValue != 0;
}

inline INT ASLANServerLink::eventgetMaxPlayers()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_getMaxPlayers), &Parms, 0);
    return Parms.ReturnValue;
}

inline INT ASLANServerLink::eventgetNbPlayers()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_getNbPlayers), &Parms, 0);
    return Parms.ReturnValue;
}

inline INT ASLANServerLink::eventgetTimeLimit()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_getTimeLimit), &Parms, 0);
    return Parms.ReturnValue;
}

inline INT ASLANServerLink::eventgetPBServerSetting()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_getPBServerSetting), &Parms, 0);
    return Parms.ReturnValue;
}

inline INT ASLANServerLink::eventGetServerPort()
{
    SLANServerLink_IntReturn_Parms Parms;
    Parms.ReturnValue = 0;
    ProcessEvent(FindFunctionChecked(NAME_GetServerPort), &Parms, 0);
    return Parms.ReturnValue;
}

#endif // VERSUS_LAN_LINKS_H
