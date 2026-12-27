// Work item 0223: Versus RVA 0x55560-0x5578d (Core UnProp.cpp).
// UClassProperty::Serialize/ImportText, UNameProperty::Identical/ExportTextItem/
// ImportText, UStrProperty::Link. Names follow Unreal Engine 2 (vtable labels).
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/archive.h"
#include "../core/containers.h"

enum { CPF_Native = 0x1000, CPF_NeedCtorLink = 0x400000 };
enum { PPF_Delimited = 2 };

#include "../core/name_table.h"
#include "field.h"
#include "uclass.h"
#include "property_types.h"

extern "C" __declspec(dllimport) TCHAR *__cdecl wcscpy(TCHAR *, const TCHAR *);
extern "C" __declspec(dllimport) TCHAR *__cdecl wcscat(TCHAR *, const TCHAR *);
INT __cdecl appSprintf(TCHAR *Dest, const TCHAR *Fmt, ...);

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

void UNameProperty::ExportTextItem(TCHAR *ValueStr, BYTE *PropertyValue, BYTE *DefaultValue, INT PortFlags) const
{
    FName Temp = *(FName *)PropertyValue;
    Temp.SetFlags(RF_DebugPostLoad);
    if (!(PortFlags & PPF_Delimited))
        wcscpy(ValueStr, *Temp);
    else
        appSprintf(ValueStr, L"\"%s\"", *Temp);
    TCHAR Num[32];
    appSprintf(Num, L"\xa7(%i)", Temp.Index);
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
    Name.SetFlags(RF_DebugPostLoad);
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
#include "../core/memory_allocator.h"
#include "struct_is_child_of.h"
void Escape( void* );
// Scaffolding for the link: an object, so that its functions are reached through the vtable.
inline void *operator new(unsigned int, void *Mem) { return Mem; }
void Driver_556b0( UNameProperty* P, const TCHAR* Buffer, BYTE* Data, INT PortFlags, TCHAR* S, INT N, UBOOL D )
{
	Escape( &FName::Names );
	Escape( ::new(P) UNameProperty );
	Escape( (void*)ReadToken( Buffer, S, N, D ) );
}
