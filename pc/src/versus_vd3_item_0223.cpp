// Work item 0223: Versus RVA 0x55560-0x5578d (Core UnProp.cpp).
// UClassProperty::Serialize/ImportText, UNameProperty::Identical/ExportTextItem/
// ImportText, UStrProperty::Link. Names follow Unreal Engine 2 (vtable labels).
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_core_archive.h"


enum { CPF_Native = 0x1000, CPF_NeedCtorLink = 0x400000 };
enum { RF_TagExp = 0x20000000 };  // neutral: retail sets name flag 0x20000000 on export/import
enum { PPF_Delimited = 2 };

template<class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

#include "versus_core_name_table.h"

class UObject;

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *, const TCHAR *);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

class UClass;

class UObject
{
public:
    virtual void Slot00(); virtual void Slot01(); virtual void Slot02(); virtual void Slot03();
    virtual void Slot04(); virtual void Slot05(); virtual void Slot06(); virtual void Slot07();
    virtual void Slot08(); virtual void Slot09();
    virtual void Serialize(FArchive &Ar);
    virtual void Slot11(); virtual void Slot12(); virtual void Slot13(); virtual void Slot14();
    virtual void Slot15(); virtual void Slot16(); virtual void Slot17(); virtual void Slot18();
    virtual void Slot19(); virtual void Slot20(); virtual void Slot21(); virtual void Slot22();
    virtual void Slot23(); virtual void Slot24(); virtual void Slot25();
    virtual INT GetPropertiesSize();          // slot 26 (UStruct)

    INT Index;              // +0x04
    UObject *HashNext;      // +0x08
    void *StateFrame;       // +0x0c
    void *_Linker;          // +0x10
    INT _LinkerIndex;       // +0x14
    UObject *Outer;         // +0x18
    DWORD ObjectFlags;      // +0x1c
    FName Name;             // +0x20
    UClass *Class;          // +0x24
};

class UField : public UObject
{
public:
    UField *SuperField;     // +0x28
    UField *Next;           // +0x2c
};

class UStruct : public UField
{
public:
    UBOOL IsChildOf(const UStruct *SomeBase) const
    {
        for (const UStruct *Struct = this; Struct; Struct = (const UStruct *)Struct->SuperField)
            if (Struct == SomeBase)
                return 1;
        return 0;
    }
};

class UClass : public UStruct
{
public:
    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
};

class UProperty : public UField
{
public:
    _WORD ArrayDim;         // +0x30
    _WORD ElementSize;      // +0x32
    DWORD PropertyFlags;    // +0x34
    FName Category;         // +0x38
    INT Offset;             // +0x3c
    BYTE unk_40[0x58 - 0x40];

    void Serialize(FArchive &Ar);
};

class UObjectProperty : public UProperty
{
public:
    UClass *PropertyClass;  // +0x58
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

class UClassProperty : public UObjectProperty
{
public:
    UClass *MetaClass;      // +0x5c
    void Serialize(FArchive &Ar);
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

class UNameProperty : public UProperty
{
public:
    UBOOL Identical(const void *A, const void *B) const;
    void ExportTextItem(TCHAR *ValueStr, BYTE *PropertyValue, BYTE *DefaultValue, INT PortFlags) const;
    const TCHAR *ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const;
};

class UStrProperty : public UProperty
{
public:
    INT Link(FArchive &Ar, UProperty *Prev);
};

void UClassProperty::Serialize(FArchive &Ar)
{
    UProperty::Serialize(Ar);
    Ar << (UObject *&)PropertyClass;
    Ar << (UObject *&)MetaClass;
}

const TCHAR *UClassProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    const TCHAR *Result = UObjectProperty::ImportText(Buffer, Data, PortFlags);
    if (Result) {
        // Validate metaclass.
        UClass *&C = *(UClass **)Data;
        if ((C && C->Class != UClass::StaticClass()) || !C->IsChildOf(MetaClass))
            C = 0;
    }
    return Result;
}

UBOOL UNameProperty::Identical(const void *A, const void *B) const
{
    return *(const FName *)A == (B ? *(const FName *)B : FName(NAME_None));
}

extern const TCHAR UNameProperty_NumberFmt[];  // 0x10c51940

void UNameProperty::ExportTextItem(TCHAR *ValueStr, BYTE *PropertyValue, BYTE *DefaultValue, INT PortFlags) const
{
    FName Temp = *(FName *)PropertyValue;
    Temp.SetFlags(RF_TagExp);
    if (!(PortFlags & PPF_Delimited))
        wcscpy(ValueStr, *Temp);
    else
        appSprintf(ValueStr, L"\"%s\"", *Temp);
    TCHAR Num[32];
    appSprintf(Num, UNameProperty_NumberFmt, Temp.Index);
    wcscat(ValueStr, Num);
}

// 0x53ec0: UnProp.cpp's static ReadToken helper (link-time register convention).
const TCHAR *ReadToken(const TCHAR *Buffer, TCHAR *String, INT MaxLen, UBOOL DottedNames);
// 0x11960: strips a numeric marker out of Str and returns it (neutral name, see item 0069).
INT ExtractNumberMarker_11960(TCHAR *Str);

const TCHAR *UNameProperty::ImportText(const TCHAR *Buffer, BYTE *Data, INT PortFlags) const
{
    TCHAR Temp[1024];
    Buffer = ReadToken(Buffer, Temp, 1024, 0);
    if (Temp[0] == '\'')
        Buffer = ReadToken(Buffer + 1, Temp, 1024, 0) + 1;
    if (!Buffer)
        return 0;
    ExtractNumberMarker_11960(Temp);
    FName Name(Temp, FNAME_Add);
    *(FName *)Data = Name;
    Name.SetFlags(RF_TagExp);
    return Buffer;
}

INT UStrProperty::Link(FArchive &Ar, UProperty *Prev)
{
    ElementSize = 12; // sizeof(FString)
    Offset = (((UStruct *)Outer)->GetPropertiesSize() + 3) & ~3;
    if (!(PropertyFlags & CPF_Native))
        PropertyFlags |= CPF_NeedCtorLink;
    return Offset - ((UStruct *)Outer)->GetPropertiesSize();
}

// Scaffolding for the LTCG link of UNameProperty::ImportText, not part of the unit.
// ReadToken (0x53ec0) is a separate retail function; this /GL stand-in (copied
// from item 0217) only lets the linker pick the retail register convention.
extern "C" __declspec(dllimport) int __cdecl _wcsicmp( const TCHAR* A, const TCHAR* B );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcsstr( const TCHAR*, const TCHAR* );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcschr( const TCHAR*, TCHAR );
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
extern "C" __declspec(dllimport) int __cdecl _wtoi( const TCHAR* S );
__declspec(noinline) const TCHAR* CopyColorCode( const TCHAR* Buffer, TCHAR* String, INT& Count, INT MaxLength )
{
	TCHAR C = *Buffer;
	if( C == 0xa7 )
	{
		do
		{
			String[Count++] = C;
			C = *++Buffer;
		} while( C != ')' );
		String[Count++] = C;
		Buffer++;
	}
	return Buffer;
}
__declspec(noinline) const TCHAR* ReadToken( const TCHAR* Buffer, TCHAR* String, INT MaxLength, UBOOL DottedNames )
{
	INT Count = 0;
	if( *Buffer == '"' )
	{
		Buffer = CopyColorCode( Buffer+1, String, Count, MaxLength );
		while( *Buffer && *Buffer!='"' && *Buffer!=13 && *Buffer!=10 && Count<MaxLength-1 )
			String[Count++] = *Buffer++;
		if( Count==MaxLength-1 )
			return 0;
		if( *Buffer++ != '"' )
			return 0;
	}
	else
	{
		Buffer = CopyColorCode( Buffer, String, Count, MaxLength );
		while( *Buffer && *Buffer!=' ' && Count<MaxLength-1 && (DottedNames || *Buffer!='.') )
			String[Count++] = *Buffer++;
		if( Count==MaxLength-1 )
			return 0;
	}
	String[Count] = 0;
	return Buffer;
}
#include "versus_malloc.h"
void Escape( void* );
typedef const TCHAR* (UNameProperty::*ImportTextFn)( const TCHAR*, BYTE*, INT ) const;
void Driver_556b0( UNameProperty* P, const TCHAR* Buffer, BYTE* Data, INT PortFlags, TCHAR* S, INT N, UBOOL D )
{
	Escape( &FName::Names );
	ImportTextFn F = &UNameProperty::ImportText;
	Escape( &F );
	(P->*F)( Buffer, Data, PortFlags );
	Escape( (void*)ReadToken( Buffer, S, N, D ) );
}
