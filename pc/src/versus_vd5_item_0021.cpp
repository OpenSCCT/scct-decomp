// Work item w3 0021: UObjectProperty::ImportText (RVA 0x55300), UnProp.cpp.
// vtable UObjectProperty@30c808 slot 33. Built /GL in retail: the callees it
// reaches use link-time register conventions. ReadToken and UStruct::IsChildOf
// have stand-in bodies at the end; the others are linked in from their own sources.
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_malloc.h"
#include "versus_core_globals.h"
#include "versus_core_feedback_context.h"


enum { PPF_CheckReferences = 4 };
enum { LOAD_NoWarn = 2 };

extern "C" __declspec(dllimport) int __cdecl _wcsicmp( const TCHAR* A, const TCHAR* B );

class UClass;
class UStruct;

class UObject
{
public:
	virtual ~UObject();
	INT Index;
	UObject* HashNext;
	void* StateFrame;
	void* _Linker;
	INT _LinkerIndex;
	UObject* Outer;
	DWORD ObjectFlags;
	INT Name;
	UClass* Class;

	UClass* GetClass() const { return Class; }
	const TCHAR* GetFullName( TCHAR* Str = 0 ) const;    // RVA 0x15e10
	const TCHAR* GetPathName( UObject* StopOuter = 0, TCHAR* Str = 0 ) const;
	UBOOL IsA( UClass* SomeBase ) const;
	UBOOL IsIn( UObject* SomeOuter ) const;
	static UObject* StaticFindObject( UClass* Class, UObject* InOuter, const TCHAR* Name, UBOOL ExactClass = 0 ); // RVA 0x17630
	static UObject* StaticLoadObject( UClass* Class, UObject* InOuter, const TCHAR* Name, const TCHAR* Filename, DWORD LoadFlags, void* Sandbox ); // RVA 0x1adb0
	static UBOOL ResolveName( UObject*& InPackage, const TCHAR* InName, TCHAR* OutName, UBOOL Create, UBOOL Throw );
	static UObject* GObjHash[4096];
};
#define ANY_PACKAGE ((UObject*)-1)

class UField : public UObject
{
public:
	UField* SuperField;
	UField* Next;
};

class UStruct : public UField
{
public:
	UBOOL IsChildOf( const UStruct* SomeBase ) const;     // RVA 0x158b0
};

class UClass : public UStruct
{
public:
	static UClass PrivateStaticClass;                     // VA 0x10cc9b18
};

class UProperty : public UField
{
public:
	short ArrayDim;
	_WORD ElementSize;
	DWORD PropertyFlags;
	INT Category;
	INT Offset;
	INT unk_40[6];
};

class UObjectProperty : public UProperty
{
public:
	UClass* PropertyClass;   // +0x58
	// Virtual (vtable slot 33) in retail; declared non-virtual here so the
	// driver can take its address and keep the standard thiscall convention.
	const TCHAR* ImportText( const TCHAR* Buffer, BYTE* Data, INT PortFlags ) const;
};

const TCHAR* ReadToken( const TCHAR* Buffer, TCHAR* String, INT MaxLen, UBOOL DottedNames ); // RVA 0x53ec0
INT ExtractNumberMarker_11960( TCHAR* Str );               // RVA 0x11960

// RVA 0x55300
const TCHAR* UObjectProperty::ImportText( const TCHAR* InBuffer, BYTE* Data, INT PortFlags ) const
{
	TCHAR Temp[1024], Other[1024];
	const TCHAR* Buffer = ReadToken( InBuffer, Temp, 1024, 1 );
	if( !Buffer )
		return 0;
	ExtractNumberMarker_11960( Temp );
	if( _wcsicmp( Temp, L"None" ) == 0 )
	{
		*(UObject**)Data = 0;
	}
	else
	{
		while( *Buffer == ' ' )
			Buffer++;
		if( *Buffer++ != '\'' )
		{
			ExtractNumberMarker_11960( Temp );
			*(UObject**)Data = StaticFindObject( PropertyClass, ANY_PACKAGE, Temp );
			if( !*(UObject**)Data )
			{
				if( PortFlags & PPF_CheckReferences )
					GWarn->Logf( NAME_Warning, L"%s: unresolved reference to '%s'", GetFullName(), InBuffer );
				return 0;
			}
		}
		else
		{
			Buffer = ReadToken( Buffer, Other, 1024, 1 );
			if( !Buffer )
				return 0;
			if( *Buffer++ != '\'' )
				return 0;
			UClass* ObjectClass = (UClass*)StaticFindObject( &UClass::PrivateStaticClass, ANY_PACKAGE, Temp );
			if( !ObjectClass )
			{
				if( PortFlags & PPF_CheckReferences )
					GWarn->Logf( NAME_Error, L"%s: unresolved cast in '%s'", GetFullName(), InBuffer );
				return 0;
			}
			ExtractNumberMarker_11960( Other );
			ExtractNumberMarker_11960( Other );
			UObject* Obj = StaticFindObject( ObjectClass, ANY_PACKAGE, Other );
			if( !Obj )
				Obj = StaticLoadObject( ObjectClass, 0, Other, 0, LOAD_NoWarn, 0 );
			if( Obj && (PortFlags & PPF_CheckReferences) && !Obj->GetClass()->IsChildOf( PropertyClass ) )
				GWarn->Logf( NAME_Error, L"%s: bad cast in '%s'", GetFullName(), InBuffer );
			if( !Obj )
			{
				if( PortFlags & PPF_CheckReferences )
					GWarn->Logf( NAME_Warning, L"%s: unresolved reference to '%s'", GetFullName(), InBuffer );
				*(UObject**)Data = Obj;
				return 0;
			}
			*(UObject**)Data = Obj;
		}
	}
	return Buffer;
}

// ---------------------------------------------------------------------------
// Scaffolding for the LTCG link, not part of the unit. These /GL stand-ins for
// separate retail functions only let the linker pick the retail register
// conventions (ReadToken: Buffer EAX, MaxLen EDX, DottedNames ECX, String on
// the stack; IsChildOf: this EAX, base ECX). Only ImportText's bytes are compared.
extern "C" __declspec(dllimport) TCHAR* __cdecl wcsstr( const TCHAR*, const TCHAR* );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcschr( const TCHAR*, TCHAR );
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* D, const TCHAR* S );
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
__declspec(noinline) UBOOL UStruct::IsChildOf( const UStruct* SomeBase ) const
{
	for( const UStruct* Struct = this; Struct; Struct = (const UStruct*)Struct->SuperField )
		if( Struct == SomeBase )
			return 1;
	return 0;
}
void Escape( void* );
extern UClass DriverClassB;
typedef const TCHAR* (UObjectProperty::*ImportTextFn)( const TCHAR*, BYTE*, INT ) const;
void Driver_55300( UObjectProperty* P, const TCHAR* Buffer, BYTE* Data, INT PortFlags, UObject* O, const TCHAR* M, UBOOL E )
{
	Escape( &GWarn );
	Escape( &UObject::GObjHash );
	UBOOL (*ResolveByString)( UObject*&, const TCHAR*, TCHAR*, UBOOL, UBOOL ) = &UObject::ResolveName;
	Escape( (void*)ResolveByString );
	Escape( UObject::StaticFindObject( &DriverClassB, O, M, E ) );
	ImportTextFn F = &UObjectProperty::ImportText;
	Escape( &F );
	(P->*F)( Buffer, Data, PortFlags );
}
