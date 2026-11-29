// versus_keyboard_profile_save.cpp -- script native that writes a keyboard profile ini file
//
// The native at RVA 0x161cc0 formats "<folder>\<profile>_kbd_<0|1>", appends ".ini", asks the
// input object for the name of every key ("KEYNAME %d") and stores one "IK_<name>" binding per
// key in the [Engine.Input] section, then the fixed mouse, menu and chat bindings.
#include "versus_build.h"

typedef unsigned char BYTE;
typedef unsigned short TCHAR;
typedef char ANSICHAR;
typedef int INT;
typedef unsigned int UINT;
typedef unsigned long DWORD;

#define TEXT(s) L##s

extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* Dest, const TCHAR* Src );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscat( TCHAR* Dest, const TCHAR* Src );
extern "C" __declspec(dllimport) INT __stdcall MultiByteToWideChar( UINT CodePage, DWORD Flags,
    const ANSICHAR* Src, INT SrcLen, TCHAR* Dest, INT DestLen );
extern "C" void* __cdecl _alloca( unsigned int Size );

INT appSprintf( TCHAR* Dest, const TCHAR* Fmt, ... );

// The count of wide characters an ANSI string converts to, terminator included.
inline INT winGetSizeUNICODE( const ANSICHAR* InACh )
{
    return MultiByteToWideChar( 0, 0, InACh, -1, 0, 0 );
}

// Converts an ANSI string into the given buffer.
inline TCHAR* winToUNICODE( TCHAR* ACh, const ANSICHAR* InACh, INT Count )
{
    MultiByteToWideChar( 0, 0, InACh, -1, ACh, Count );
    return ACh;
}

#define appAlloca(size) ((size==0) ? 0 : _alloca((size+7)&~7))
#define ANSI_TO_TCHAR(str) \
    winToUNICODE((TCHAR*)appAlloca(winGetSizeUNICODE(str)*sizeof(TCHAR)),str,winGetSizeUNICODE(str))

class FString {
public:
    TCHAR* Data;
    INT ArrayNum;
    INT ArrayMax;

    FString() : Data( 0 ), ArrayNum( 0 ), ArrayMax( 0 ) {}
    FString( const TCHAR* In );
    FString( const ANSICHAR* In );
    ~FString();
    FString& operator=( const FString& Other );
    const TCHAR* operator*() const { return ArrayNum ? Data : TEXT(""); }
    INT Len() const { return ArrayNum ? ArrayNum - 1 : 0; }
    static FString Printf( const TCHAR* Fmt, ... );
};

class FOutputDevice {
public:
    virtual void Serialize( const TCHAR* V, INT Event ) = 0;
};

class FStringOutputDevice : public FString, public FOutputDevice {
public:
    FStringOutputDevice( const TCHAR* InStr = TEXT("") ) : FString( InStr ) {}
    void Serialize( const TCHAR* V, INT Event );
};

class FExec {
public:
    virtual INT Exec( const TCHAR* Cmd, FOutputDevice& Ar ) = 0;
};

class FConfigCache {
public:
    virtual void unk_vf00();
    virtual void unk_vf04();
    virtual void unk_vf08();
    virtual void unk_vf0c();
    virtual void unk_vf10();
    virtual void unk_vf14();
    virtual void unk_vf18();
    virtual void unk_vf1c();
    virtual void unk_vf20();
    virtual void unk_vf24();
    virtual void SetString( const TCHAR* Section, INT unk_arg, const TCHAR* Key,
        const TCHAR* Value, const TCHAR* Filename );
    virtual void Flush( INT Read, const TCHAR* Filename );
};
extern FConfigCache* GConfig;

// The folder the profile files are written to: the first "%s" of the path format.
extern TCHAR unk_c91d40[];

struct FFrame;

class UObject {
public:
    virtual void unk_vf00();
    BYTE unk_04[0x24];
};

typedef void (UObject::*Native)( FFrame& TheStack, void* const Result );
extern Native GNatives[];

struct FFrame : public FOutputDevice {
    void* Node;
    UObject* Object;
    BYTE* Code;

    void Step( UObject* Context, void* const Result )
    {
        INT B = *Code++;
        (Context->*GNatives[B])( *this, Result );
    }
};

// The object that answers "KEYNAME <n>" through its FExec base at +0x2c.
class UnnamedKeyNamer_4a4 : public UObject {
public:
    INT unk_28;
};
class UnnamedKeyNamerExec_4a4 : public UnnamedKeyNamer_4a4, public FExec {
};

class UnnamedOwner_30 {
public:
    BYTE unk_00[0x4a4];
    UnnamedKeyNamerExec_4a4* unk_4a4;
};

class UnnamedOwner_2c {
public:
    BYTE unk_00[0x30];
    UnnamedOwner_30* unk_30;
};

class UnnamedOwner_28 {
public:
    BYTE unk_00[0x2c];
    UnnamedOwner_2c* unk_2c;
};

// The object the native belongs to. Its class is not identified yet.
class UnnamedKeyboardProfile_161cc0 : public UObject {
public:
    UnnamedOwner_28* unk_28;
    BYTE unk_2c[0x498 - 0x2c];
    FString unk_498[45];
    BYTE unk_6b4[0x6c0 - 0x6b4];
    INT unk_6c0[45];

    void execSaveKeyboardProfile( FFrame& Stack, void* const Result );
};

// UnnamedKeyboardProfile_161cc0::execSaveKeyboardProfile (the name is invented)
void UnnamedKeyboardProfile_161cc0::execSaveKeyboardProfile( FFrame& Stack, void* const Result )
{
    FString ProfileName;
    Stack.Step( Stack.Object, &ProfileName );
    INT Index = 0;
    Stack.Step( Stack.Object, &Index );
    Stack.Code++;

    TCHAR Path[400];
    TCHAR FileName[256];
    if( Index > 0 )
        appSprintf( Path, TEXT("%s\\%s_kbd_1"), unk_c91d40, ProfileName );
    else
        appSprintf( Path, TEXT("%s\\%s_kbd_0"), unk_c91d40, ProfileName );
    wcscpy( FileName, Path );
    wcscat( FileName, TEXT(".ini") );

    for( INT Key = 0; Key < 255; Key++ ) {
        switch( Key ) {
        case 0x1b:
        case 0x74:
        case 0x75:
        case 0xe4:
        case 0xe5:
        case 0xec:
        case 0xed:
            break;
        default:
            {
                FString KeyName;
                KeyName = FString::Printf( ANSI_TO_TCHAR("KEYNAME %d"), Key );
                FStringOutputDevice Ar;
                unk_28->unk_2c->unk_30->unk_4a4->Exec( *KeyName, Ar );
                FString Name( *Ar );
                if( Name.Len() > 0 ) {
                    TCHAR KeyIni[256];
                    wcscpy( KeyIni, ANSI_TO_TCHAR("IK_") );
                    wcscat( KeyIni, *Name );
                    FString Value( "" );
                    for( INT i = 0; i < 45; i++ ) {
                        if( unk_6c0[i] == Key ) {
                            Value = unk_498[i];
                            break;
                        }
                    }
                    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, KeyIni, *Value,
                        FileName );
                }
            }
            break;
        }
    }

    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseX"),
        ANSI_TO_TCHAR("Axis aMouseX Speed=6.0"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseY"),
        ANSI_TO_TCHAR("Axis aMouseY Speed=6.0"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelDown"),
        ANSI_TO_TCHAR("WheelDown"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_MouseWheelUp"),
        ANSI_TO_TCHAR("WheelUp"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_Escape"),
        ANSI_TO_TCHAR("ShowMenu"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F5"),
        ANSI_TO_TCHAR("Talk"), FileName );
    GConfig->SetString( ANSI_TO_TCHAR("Engine.Input"), 0, ANSI_TO_TCHAR("IK_F6"),
        ANSI_TO_TCHAR("TeamTalk"), FileName );
    GConfig->Flush( 0, FileName );
}
