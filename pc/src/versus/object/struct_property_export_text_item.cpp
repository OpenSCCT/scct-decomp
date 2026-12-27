// Work item 0231: Versus RVA 0x56f20-0x570b1.
// UStructProperty::Serialize (identical-code-folded with the UByteProperty,
// UObjectProperty, UArrayProperty and UDelegateProperty versions, vtable
// slot 10) and UStructProperty::ExportTextItem (vtable slot 32), from Core's
// UnProp.cpp (UE2). ExportTextItem writes each member name as an FName
// reference ("%s\xa7(%i)=") and tags the name entry, a Versus change.
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/integer_types.h"
#include "../core/archive.h"
#include "../core/name.h"
#include "field_iterator.h"
#include "../core/containers.h"

enum { PPF_Delimited = 2 };
enum { NAME_TagExport = 0x20000000 }; // FNameEntry flag set by Versus export.

#include "../core/name_table.h"
#include "field.h"
#include "uclass.h"
#include "property_types.h"

extern "C" __declspec(dllimport) TCHAR* __cdecl wcscat( TCHAR* D, const TCHAR* S );
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
INT appSprintf( TCHAR* Dest, const TCHAR* Fmt, ... );

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
	while( Struct )
	{
		while( Field )
		{
			if( ((UClass*)Field->Class)->ClassFlags & ClassFlag )
				return;
			Field = Field->Next;
		}
		Struct = Struct->GetInheritanceSuper();
		if( Struct )
			Field = Struct->Children;
	}
}

// RVA 0x56f20
void UStructProperty::Serialize( FArchive& Ar )
{
	UProperty::Serialize( Ar );
	Ar << *(UObject**)&Struct;
}

// RVA 0x56f40
void UStructProperty::ExportTextItem( TCHAR* ValueStr, BYTE* PropertyValue, BYTE* DefaultValue, INT PortFlags ) const
{
	INT Count = 0;
	for( TFieldIterator<UProperty, CLASS_IsAUProperty> It( Struct ); It; ++It )
	{
		if( It->Port() )
		{
			for( INT Index = 0; Index < It->ArrayDim; Index++ )
			{
				TCHAR Value[65536];
				if( It->ExportText( Index, Value, PropertyValue, DefaultValue, PPF_Delimited ) )
				{
					Count++;
					if( Count == 1 )
						*ValueStr++ = '(';
					else
						*ValueStr++ = ',';
					// Versus writes the member as an FName reference and tags the name.
					if( It->ArrayDim == 1 )
					{
						ValueStr += appSprintf( ValueStr, L"%s\xa7(%i)=", *It->GetFName(), It->GetFName().GetIndex() );
						It->GetFName().SetFlags( NAME_TagExport );
					}
					else
					{
						ValueStr += appSprintf( ValueStr, L"\xa7(%i)[%i]=", It->GetFName().GetIndex(), Index );
						It->GetFName().SetFlags( NAME_TagExport );
					}
					wcscat( ValueStr, Value );
					ValueStr += wcslen( Value );
				}
			}
		}
	}
	if( Count > 0 )
	{
		*ValueStr++ = ')';
		*ValueStr = 0;
	}
}

// Scaffolding for the link, not part of the unit. The local object makes the
// compiler emit the vtable, so the virtual keeps its thiscall convention.
void Escape( void* );
void Driver_56f40( UStructProperty* P, TCHAR* S, BYTE* A, BYTE* B, INT F, FArchive* Ar )
{
	Escape( &FName::Names );
	UStructProperty Local;
	Escape( &Local );
	P->ExportTextItem( S, A, B, F );
	P->Serialize( *Ar );
}
