// Work item w3 0023: RVA 0x570c0 UStructProperty::ImportText (UnProp.cpp, UE2).
// vtable UStructProperty@30c628 slot 33. LTCG object (callees take registers).
#include "versus_build.h"
#include "unreal_types.h"
#include "versus_core_names.h"
#include "versus_core_field_iterator.h"


#define NAME_SIZE 64
#define PPF_Delimited 2


extern "C" __declspec(dllimport) int __cdecl _wtoi( const TCHAR* S );

template<class T> class TArray
{
public:
    T *Data;
    INT ArrayNum;
    INT ArrayMax;
    T &operator()(INT i) { return Data[i]; }
};

#include "versus_core_name_table.h"
#include "versus_core_feedback_context.h"

class UClass;
class UStruct;

class UObject
{
public:
	virtual ~UObject();
	INT Index;
	void* HashNext;
	void* StateFrame;
	void* _Linker;
	INT _LinkerIndex;
	UObject* Outer;
	DWORD ObjectFlags;
	FName Name;
	UClass* Class;
	const TCHAR* GetName() const { return *Name; }
};

class UField : public UObject
{
public:
	UField* SuperField;
	UField* Next;
};

class UStruct : public UField
{
public:
	UField* Children;   // +0x30
	virtual void s01(); virtual void s02(); virtual void s03(); virtual void s04();
	virtual void s05(); virtual void s06(); virtual void s07(); virtual void s08();
	virtual void s09(); virtual void s10(); virtual void s11(); virtual void s12();
	virtual void s13(); virtual void s14(); virtual void s15(); virtual void s16();
	virtual void s17(); virtual void s18(); virtual void s19(); virtual void s20();
	virtual void s21(); virtual void s22(); virtual void s23(); virtual void s24();
	virtual void s25(); virtual void s26();
	virtual UStruct* GetInheritanceSuper();   // slot 27, +0x6c
};

class UClass : public UStruct
{
public:
	INT unk_34[21];
	DWORD ClassCastFlags;   // +0x88
};

class UProperty : public UField
{
public:
	short ArrayDim;       // +0x30
	short ElementSize;    // +0x32
	DWORD PropertyFlags;
	INT Category;
	INT Offset;           // +0x3c
	INT GetSize() const { return ArrayDim * ElementSize; }

	virtual void v01(); virtual void v02(); virtual void v03(); virtual void ProcessEvent();
	virtual void ProcessDelegate(); virtual void ProcessState(); virtual void ProcessRemoteFunction(); virtual void PostLoad();
	virtual void Destroy(); virtual void Serialize(); virtual void v11(); virtual void GotoState();
	virtual void GotoLabel(); virtual void InitExecution(); virtual void ShutdownAfterError(); virtual void PostEditChange();
	virtual void v17(); virtual void ScriptConsoleExec(); virtual void Register(); virtual void LanguageChange();
	virtual void v21(); virtual void AddCppProperty(); virtual void v23(); virtual void Bind();
	virtual void v25(); virtual void v26(); virtual void CleanupDestroyed(); virtual void Link();
	virtual void v29(); virtual void v30(); virtual void v31(); virtual void ExportTextItem();
	virtual const TCHAR* ImportText( const TCHAR* Buffer, BYTE* Data, INT PortFlags ) const;  // slot 33, +0x84
	virtual void ExportText(); virtual void v35(); virtual void v36(); virtual void v37();
	virtual UBOOL Port() const;   // slot 38, +0x98
};

class UStructProperty : public UProperty
{
public:
	INT unk_40[6];
	UStruct* Struct;   // +0x58
	const TCHAR* ImportText( const TCHAR* Buffer, BYTE* Data, INT PortFlags ) const;
};

template <class T, DWORD ClassFlag>
__declspec(noinline) void TFieldIterator<T, ClassFlag>::IterateToNext()
{
	while( Struct )
	{
		while( Field )
		{
			if( Field->Class->ClassCastFlags & ClassFlag )
				return;
			Field = Field->Next;
		}
		Struct = Struct->GetInheritanceSuper();
		if( Struct )
			Field = Struct->Children;
	}
}

INT ExtractNumberMarker_11960( TCHAR* Str );   // RVA 0x11960 (Str in EAX)

// RVA 0x570c0
const TCHAR* UStructProperty::ImportText( const TCHAR* InBuffer, BYTE* Data, INT PortFlags ) const
{
	const TCHAR* Buffer = InBuffer;
	if( *Buffer++ == '(' )
	{
		while( *Buffer != ')' )
		{
			// Member name.
			TCHAR Name[NAME_SIZE];
			INT Count = 0;
			while( Count < NAME_SIZE-1 && *Buffer && *Buffer != '=' && *Buffer != '[' )
				Name[Count++] = *Buffer++;
			Name[Count] = 0;

			// Optional array index.
			INT Index = 0;
			if( *Buffer == '[' )
			{
				const TCHAR* Start = ++Buffer;
				while( *Buffer >= '0' && *Buffer <= '9' )
					Buffer++;
				if( *Buffer++ != ']' )
				{
					GWarn->Logf( NAME_Error, L"ImportText: Illegal array element in: %s", InBuffer );
					return 0;
				}
				Index = _wtoi( Start );
			}
			if( *Buffer++ != '=' )
			{
				GWarn->Logf( NAME_Error, L"ImportText: Missing key name in: %s", InBuffer );
				return 0;
			}
			if( Index < 0 )
			{
				GWarn->Logf( NAME_Error, L"ImportText: Negative array index in: %s", InBuffer );
				return 0;
			}

			// Find the member.
			ExtractNumberMarker_11960( Name );
			FName ItemName( Name, FNAME_Find );
			if( ItemName != NAME_None )
			{
				for( TFieldIterator<UProperty, CLASS_IsAUProperty> It(Struct); It; ++It )
				{
					UProperty* Property = *It;
					if( Property->Name == ItemName && Property->GetSize() && Property->Port() )
					{
						if( Index >= Property->ArrayDim )
						{
							GWarn->Logf( NAME_Error, L"ImportText: Array index out of bounds in: %s", InBuffer );
							return 0;
						}
						Buffer = Property->ImportText( Buffer, Data + Property->Offset + Index*Property->ElementSize, PortFlags | PPF_Delimited );
						if( !Buffer )
						{
							GWarn->Logf( NAME_Error, L"ImportText failed in: %s", InBuffer );
							return 0;
						}
						goto Imported;
					}
				}
			}

			// Unknown member: skip its value.
			{
				GWarn->Logf( NAME_Error, L"Unknown member %s in %s", Name, GetName() );
				INT SubCount = 0;
				while( *Buffer && *Buffer != 10 && *Buffer != 13 && (SubCount > 0 || (*Buffer != ')' && *Buffer != ',')) )
				{
					if( *Buffer == '"' )
					{
						while( *Buffer && *Buffer != '"' && *Buffer != 10 && *Buffer != 13 )
							Buffer++;
						if( *Buffer != '"' )
						{
							GWarn->Logf( NAME_Error, L"ImportText: Bad quoted string in: %s", InBuffer );
							return 0;
						}
					}
					else if( *Buffer == '(' )
						SubCount++;
					else if( *Buffer == ')' )
					{
						if( --SubCount < 0 )
						{
							GWarn->Logf( NAME_Error, L"ImportText: Bad parenthesised struct in: ", InBuffer );
							return 0;
						}
					}
					Buffer++;
				}
				if( SubCount > 0 )
				{
					GWarn->Logf( NAME_Error, L"ImportText: Incomplete parenthesised struct in: ", InBuffer );
					return 0;
				}
			}
		Imported:
			if( *Buffer == ',' )
				Buffer++;
			else if( *Buffer != ')' )
			{
				GWarn->Logf( NAME_Error, L"ImportText: Bad termination in: %s", InBuffer );
				return 0;
			}
		}
		return Buffer + 1;
	}
	GWarn->Logf( NAME_Warning, L"ImportText: Struct missing '(' in: %s", InBuffer );
	return 0;
}

// ---- Scaffolding for the LTCG link, not part of the unit. ----
#include "versus_malloc.h"
#include "versus_core_globals.h"
extern "C" __declspec(dllimport) int __cdecl _wcsicmp( const TCHAR* A, const TCHAR* B );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcsstr( const TCHAR*, const TCHAR* );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcschr( const TCHAR*, TCHAR );
extern "C" __declspec(dllimport) unsigned int __cdecl wcslen( const TCHAR* S );
extern "C" __declspec(dllimport) TCHAR* __cdecl wcscpy( TCHAR* D, const TCHAR* S );
void Escape( void* );
inline void* operator new( unsigned int, void* Mem ) { return Mem; }
void Driver_570c0( UStructProperty* P, const TCHAR* Buffer, BYTE* Data, INT PortFlags )
{
	Escape( &FName::Names );
	Escape( &GWarn );
	// Retail reaches ImportText only through the vtable: constructing the
	// object here emits the vtable, which keeps the thiscall convention.
	Escape( new( P ) UStructProperty );
	Escape( (void*)P->ImportText( Buffer, Data, PortFlags ) );
}
