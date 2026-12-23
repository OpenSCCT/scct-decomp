// object_names_link.cpp -- name lookup and object search, linked in as context
//
// Never a unit of its own: units name it as ltcg_context so that the link sees what FName's
// constructor and UObject::StaticFindObject do, and gives them retail's register conventions.
// The bodies are those of the units recorded at 0xf6b0, 0x159d0, 0x17630, 0x1ff70 and 0x3b590.
// Retail calls each from many places; noinline stands for the callers this link does not have.

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/memory_allocator.h"
#include "../core/name.h"
#include "class_flags.h"
#include "../classes/object_globals.h"
#include "field.h"

enum { INDEX_NONE = -1 };
enum { CPF_Transient = 0x2000, CPF_Config = 0x4000 };

class UClass;
class UStruct;
class UProperty;
class UObjectProperty;

class FArray
{
public:
	void* Data;
	INT ArrayNum;
	INT ArrayMax;
	INT Add( INT Count, INT ElementSize );
	void Remove( INT Index, INT Count, INT ElementSize );
	INT Num() const { return ArrayNum; }
};
template<class T> class TArray : public FArray
{
public:
	T& operator()( INT i ) { return ((T*)Data)[i]; }
	INT Add( INT Count = 1 ) { return FArray::Add( Count, sizeof(T) ); }
	void Remove( INT Index, INT Count = 1 ) { FArray::Remove( Index, Count, sizeof(T) ); }
	T Pop()
	{
		T Result = ((T*)Data)[ArrayNum - 1];
		Remove( ArrayNum - 1 );
		return Result;
	}
};

extern "C" __declspec(dllimport) int __cdecl _wcsicmp( const TCHAR* A, const TCHAR* B );
inline TCHAR appToUpper( TCHAR c ) { return (c < 'a' || c > 'z') ? c : (TCHAR)(c + 'A' - 'a'); }
inline INT appStricmp( const TCHAR* A, const TCHAR* B ) { return _wcsicmp( A, B ); }
// RVA 0xf6b0 (out of line, string in EAX).
__declspec(noinline) DWORD appStrihash( const TCHAR* Data )
{
	DWORD Hash = 0;
	while( *Data )
	{
		TCHAR Ch = appToUpper( *Data++ );
		BYTE  B  = (BYTE)Ch;
		Hash     = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
		B        = (BYTE)(Ch >> 8);
		Hash     = ((Hash >> 8) & 0x00FFFFFF) ^ GCRCTable[(Hash ^ B) & 0x000000FF];
	}
	return Hash;
}
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* D, const TCHAR* S );
// RVA 0x3b590 (out of line, name in EDI).
__declspec(noinline) FNameEntry* AllocateNameEntry( const TCHAR* Name, DWORD Index, DWORD Flags, FNameEntry* HashNext )
{
	FNameEntry* NameEntry = (FNameEntry*)GMalloc->Malloc( sizeof(FNameEntry) + wcslen( Name ) * sizeof(TCHAR), (const TCHAR*)L"NameEntry" );
	NameEntry->Index    = Index;
	NameEntry->Flags    = Flags;
	NameEntry->HashNext = HashNext;
	wcscpy( NameEntry->Name, Name );
	return NameEntry;
}
void* appMemcpy( void* Dest, const void* Src, INT Count );
inline void appMemzero( void* Dest, INT Count )
{
	BYTE* D = (BYTE*)Dest;
	for( INT i = 0; i < Count; i++ ) D[i] = 0;
}

#define ANY_PACKAGE ((UObject*)-1)

class UStruct : public UField
{
public:
	UField* Children;
	INT unk_34[12];
	UProperty* ConstructorLink;
	virtual UStruct* GetInheritanceSuper();

};
class UClass : public UStruct
{
public:
	INT unk_68[8];
	DWORD ClassFlags;
	INT unk_8c[8];
	TArray<BYTE> Defaults;
};
class UProperty : public UField
{
public:
	SWORD ArrayDim;
	SWORD ElementSize;
	DWORD PropertyFlags;
	INT unk_38;
	INT Offset;
	INT unk_40[2];
	UProperty* ConstructorLinkNext;
	INT GetSize() const { return ArrayDim * ElementSize; }
	virtual void UPropertyVirtual27();
	virtual void UPropertyVirtual28();
	virtual void UPropertyVirtual29();
	virtual void UPropertyVirtual30();
	virtual void UPropertyVirtual31();
	virtual void UPropertyVirtual32();
	virtual void ImportText( const TCHAR* Buffer, BYTE* Data, INT PortFlags );
	virtual void UPropertyVirtual34();
	virtual void CopySingleValue( void* Dest, void* Src, UObject* SuperObject );
	virtual void CopyCompleteValue( void* Dest, void* Src, UObject* SuperObject );
	virtual void DestroyValue( void* Dest );
};
class UObjectProperty : public UProperty
{
public:
	static UClass PrivateStaticClass;
	static UClass* StaticClass() { return &PrivateStaticClass; }
};

// UObject::IsA
__declspec(noinline) UBOOL UObject::IsA(UClass *SomeBase) const
{
	if( !SomeBase )
		return 1;
	for( UStruct* TempClass = Class; TempClass; TempClass = (UStruct*)TempClass->SuperField )
		if( TempClass == SomeBase )
			return 1;
	return 0;
}

// RVA 0x159d0 (out of line, this in EAX, outer in ECX).
__declspec(noinline) UBOOL UObject::IsIn( UObject* SomeOuter ) const
{
	for( UObject* It = Outer; It; It = It->Outer )
		if( It == SomeOuter )
			return 1;
	return SomeOuter == 0;
}

// RVA 0x1ff70 (out of line, this in EBX, name in EAX).
__declspec(noinline) FName::FName( const TCHAR* Name, EFindName FindType )
{
	// If empty or invalid name was specified, return NAME_None.
	if( !Name[0] )
	{
		Index = NAME_None;
		return;
	}

	// Try to find the name in the hash.
	INT iHash = appStrihash( Name ) & 4095;
	for( FNameEntry* Hash = NameHash[iHash]; Hash; Hash = Hash->HashNext )
	{
		if( appStricmp( Name, Hash->Name ) == 0 )
		{
			Index = Hash->Index;
			if( FindType == FNAME_Intrinsic )
				Names( Index )->Flags |= RF_Native;
			return;
		}
	}

	// Didn't find name.
	if( FindType == FNAME_Find )
	{
		Index = NAME_None;
		return;
	}

	// Find an available entry in the name table.
	if( Available.Num() )
	{
		Index = Available( Available.Num() - 1 );
		Available.Remove( Available.Num() - 1 );
	}
	else
	{
		Index = Names.Add();
	}

	// Allocate and set the name.
	Names( Index ) = NameHash[iHash] = AllocateNameEntry( Name, Index, 0, NameHash[iHash] );
	if( FindType == FNAME_Intrinsic )
		Names( Index )->Flags |= RF_Native;
}

// RVA 0x17630
__declspec(noinline) UObject* UObject::StaticFindObject( UClass* ObjectClass, UObject* InObjectPackage, const TCHAR* OrigInName, UBOOL ExactClass )
{
	UObject* ObjectPackage = InObjectPackage != ANY_PACKAGE ? InObjectPackage : 0;
	TCHAR InName[256];
	if( !ResolveName( ObjectPackage, OrigInName, InName, 0, 0 ) )
		return 0;

	FName ObjectName( InName, FNAME_Find );
	if( ObjectName != NAME_None )
	{
		INT iHash = ObjectName.GetIndex() & 4095;
		for( UObject* Hash = GObjHash[iHash]; Hash; Hash = Hash->HashNext )
		{
			if
			(	Hash->Name == ObjectName
			&&	(	(ObjectPackage == 0 && InObjectPackage == ANY_PACKAGE)
				||	Hash->Outer == ObjectPackage
				||	(InObjectPackage == ANY_PACKAGE && ObjectPackage && Hash->IsIn( ObjectPackage )) )
			&&	(	ObjectClass == 0
				||	(ExactClass ? Hash->Class == ObjectClass : Hash->IsA( ObjectClass )) ) )
				return Hash;
		}
	}
	return 0;
}

// Retail reaches StaticFindObject with varying classes, packages and exactness flags, which keeps
// all but its name argument on the stack. These calls stand for those callers.
void Escape( void* );
extern UClass StandInClassA, StandInClassB;
UObject* KeepFindObject( UObject* O, const TCHAR* N, const TCHAR* M, UBOOL E )
{
	Escape( &UObject::GObjHash );
	UBOOL (UObject::*Is)( UClass* ) const = &UObject::IsA;
	Escape( *(void**)&Is );
	UObject* R = UObject::StaticFindObject( &StandInClassA, ANY_PACKAGE, N, 0 );
	if( !R )
		R = UObject::StaticFindObject( &StandInClassB, O, M, E );
	if( !R )
		R = UObject::StaticFindObject( &StandInClassA, O, N, 1 );
	return R;
}
