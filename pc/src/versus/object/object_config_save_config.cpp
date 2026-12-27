// Work item w3 0010: Versus RVA 0x17010, UObject::SaveConfig (Core UnObj.cpp).
// Link-time (LTCG) object: `this` on the stack, callee pops all four words.
// Versus additions over UE2: a third "flush" argument, per-property
// CPF_GlobalConfig sections, and config files whose name contains
// "UbiAccounts" redirected to "<base>\UbiAccounts".
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../core/config_cache.h"
#include "../ubi/ubi_globals.h"
#include "../core/name.h"
#include "field_iterator.h"
#include "../classes/object_globals.h"
#include "../core/containers.h"

enum { INDEX_NONE = -1 };
enum { CPF_Config = 0x4000, CPF_GlobalConfig = 0x40000 };
enum { CLASS_Config = 0x4, CLASS_PerObjectConfig = 0x400 };

extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* D, const TCHAR* S );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcsstr( const TCHAR* S, const TCHAR* Find );
INT appSprintf( TCHAR* Dest, const TCHAR* Fmt, ... );

#include "../core/name_table.h"
#include "field.h"
#include "uclass.h"
#include "struct_is_child_of.h"
#include "uclass_defaults.h"
#include "property_types.h"

inline UBOOL IsAInline( const UObject* Obj, UClass* SomeBase )
{
	for( UClass* TempClass = Obj->Class; TempClass; TempClass = (UClass*)TempClass->SuperField )
		if( TempClass == SomeBase )
			return 1;
	return 0;
}

// TMap<FString,FString> (published at 0x14900, item 0082).
DWORD appStrihash( const TCHAR* Data );
inline DWORD GetTypeHash( const FString& S ) { return appStrihash( *S ); }
struct TPairStringString
{
	INT HashNext;
	FString Key;
	FString Value;
	TPairStringString( const TCHAR* InKey, const TCHAR* InValue ); // RVA 0x14f90 (`this` on the stack)
	~TPairStringString();
};
class TPairArray : public FArray
{
public:
	TPairStringString& operator()( INT i ) { return ((TPairStringString*)Data)[i]; }
};
class TStringMap
{
public:
	TPairArray Pairs;
	INT* Hash;
	INT HashCount;
	void Rehash();
	FString& Add( const TCHAR* InKey, const TCHAR* InValue );
	INT Remove( const TCHAR* Key );       // 0x1f330
};
class FConfigSection : public TStringMap
{
};

// RVA 0x20080: maps a package name to its file name (published with item 0098).
const TCHAR* GetLocalizedPackageName( FName Name );

class FObjectIterator
{
public:
	__stdcall ~FObjectIterator();         // RVA 0x4a550 (folded empty `ret 4`)
	operator UBOOL() { return Index < Array->Num(); }
	UObject* operator*() { return (*Array)( Index ); }
	UObject* operator->() { return (*Array)( Index ); }
	TArray<UObject*>* Array;
	INT Index;
};
// RVA 0x4a550: empty in retail (folded `ret 4`, `this` on the stack). The
// stand-in body (scaffolding) only keeps the link from discarding the call.
void DestroyIteratorStandIn( INT );
__declspec(noinline) inline __stdcall FObjectIterator::~FObjectIterator()
{
	DestroyIteratorStandIn( 0 );
	DestroyIteratorStandIn( Index );
}
template<class T> class TObjectIterator : public FObjectIterator
{
public:
	// RVA 0x1f410 for UClass (this in ESI).
	__declspec(noinline) TObjectIterator()
	{
		Array = &UObject::GObjObjects;
		Index = -1;
		++*this;
	}
	void operator++()
	{
		while( ++Index < Array->Num() && (!(*Array)( Index ) || !IsAInline( (*Array)( Index ), T::StaticClass() )) );
	}
	T* operator*() { return (T*)(*Array)( Index ); }
	T* operator->() { return (T*)(*Array)( Index ); }
};

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
	while( Struct )
	{
		while( Field )
		{
			if( Field->Class->ClassFlags & ClassFlag )
				return;
			Field = Field->Next;
		}
		Struct = Struct->GetInheritanceSuper();
		if( Struct )
			Field = Struct->Children;
	}
}

// RVA 0x17010
void UObject::SaveConfig( DWORD Flags, const TCHAR* InFilename, UBOOL Flush )
{
	UBOOL PerObject = ((GetClass()->ClassFlags & CLASS_PerObjectConfig) && GetIndex() != INDEX_NONE);
	const TCHAR* Filename
	=	InFilename ? InFilename
	:	(PerObject && Outer != UObject::GObjTransientPkg) ? *GetOuter()->GetFName()
	:	GetLocalizedPackageName( GetClass()->ClassConfigName );

	TCHAR FilenameBuf[400];
	appSprintf( FilenameBuf, Filename );
	if( wcsstr( FilenameBuf, L"UbiAccounts" ) )
		appSprintf( FilenameBuf, L"%s\\UbiAccounts", GUbiAccountsDir );

	for( TFieldIterator<UProperty, CLASS_IsAUProperty> It( GetClass() ); It; ++It )
	{
		DWORD PropertyFlags = It->PropertyFlags;
		if( (PropertyFlags & Flags) == Flags && PropertyFlags )
		{
			const TCHAR* Section;
			if( PerObject )
				Section = *GetFName();
			else if( PropertyFlags & CPF_GlobalConfig )
				Section = It->GetOwnerClass()->GetPathName();
			else
				Section = GetClass()->GetPathName();
			const TCHAR* Key = It->GetName();
			TCHAR SectionBuf[256];
			wcscpy( SectionBuf, Section );
			TCHAR Value[1024] = { L""[0] };   // TEXT("")
			if( IsAInline( *It, UArrayProperty::StaticClass() ) )
			{
				FConfigSection* Sec = GConfig->GetSectionPrivate( SectionBuf, 0, 1, 0, FilenameBuf );
				Sec->Remove( Key );
				FArray* Array = (FArray*)((BYTE*)this + It->Offset);
				INT ElementSize = ((UArrayProperty*)*It)->Inner->ElementSize;
				for( INT i = 0; i < Array->Num(); i++ )
				{
					TCHAR Buffer[1024] = { L""[0] };   // TEXT("")
					BYTE* Elem = (BYTE*)Array->Data + i * ElementSize;
					((UArrayProperty*)*It)->Inner->ExportTextItem( Buffer, Elem, Elem, 0 );
					Sec->Add( Key, Buffer );
				}
			}
			else
			{
				TCHAR TempKey[256];
				for( INT Index = 0; Index < It->ArrayDim; Index++ )
				{
					if( It->ArrayDim != 1 )
					{
						appSprintf( TempKey, L"%s[%i]", It->GetName(), Index );
						Key = TempKey;
					}
					It->ExportText( Index, Value, (BYTE*)this, (BYTE*)this, 0 );
					GConfig->SetString( SectionBuf, 0, Key, Value, FilenameBuf );
				}
			}
		}
	}
	if( Flush )
		GConfig->Flush( 0 );

	UClass* BaseClass;
	for( BaseClass = GetClass(); BaseClass->GetSuperClass(); BaseClass = BaseClass->GetSuperClass() )
		if( !(BaseClass->GetSuperClass()->ClassFlags & CLASS_Config) )
			break;
	for( TObjectIterator<UClass> It; It; ++It )
		if( It->IsChildOf( BaseClass ) )
			It->GetDefaultObject()->LoadConfig( 1 );
}

// ---- Scaffolding for the link, not part of the unit: callees given bodies so
// the link gives them their retail conventions (published separately). ----
TCHAR appToUpper( TCHAR c );
__declspec(noinline) inline DWORD appStrihash( const TCHAR* Data )
{
	DWORD Hash = 0;
	while( *Data )
	{
		TCHAR Ch = appToUpper( *Data++ );
		BYTE B = (BYTE)Ch;
		Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
		B = (BYTE)(Ch >> 8);
		Hash = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
	}
	return Hash;
}
inline void* operator new( unsigned int Size, void* Mem ) { return Mem; }
// RVA 0x14900
FString& TStringMap::Add( const TCHAR* InKey, const TCHAR* InValue )
{
	TPairStringString& Pair = *new( &((TPairStringString*)Pairs.Data)[Pairs.FArray::Add( 1, sizeof(TPairStringString) )] ) TPairStringString( InKey, InValue );
	INT iHash = GetTypeHash( Pair.Key ) & (HashCount - 1);
	Pair.HashNext = Hash[iHash];
	Hash[iHash] = Pairs.ArrayNum - 1;
	if( HashCount * 2 + 8 < Pairs.ArrayNum )
	{
		HashCount *= 2;
		Rehash();
	}
	return Pair.Value;
}
// RVA 0x20080
const TCHAR* GetLocalizedPackageName( FName Name );
void Escape( void* );
void Driver_17010( UObject* A, UObject* B, const TCHAR* F, DWORD Flags, TStringMap* M )
{
	M->Add( F, F );
	Escape( &GMalloc );
	Escape( &GConfig );
	Escape( &FName::Names );
	Escape( &UObject::GObjObjects );
	Escape( &UObject::GObjTransientPkg );
	A->SaveConfig();
	B->SaveConfig( Flags, F, 0 );
	A->SaveConfig( Flags, 0, 1 );
}
