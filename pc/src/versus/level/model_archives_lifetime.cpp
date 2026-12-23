/*
 * Work item 0319 (wave 3): Versus RVA 0x10a730-0x10a839.
 *
 * All three functions come from an object compiled with /GL and linked with
 * /LTCG (register or stack-this calling conventions, no prologue on the
 * thiscall ones). Class names are neutral: no vtable labels or strings tie
 * them to a known Unreal class.
 *
 *  0x10a730  UnnamedResource_a730 constructor           this on stack, ret 0x14
 *  0x10a7c0  UnnamedStrings_a7c0 constructor            this in EAX
 *  0x10a7e0  UnnamedStrings_a7c0 destructor             this on stack, ret 4
 */
#include "../build.h"
#include "../../unreal_types.h"
#include "../core/memory_allocator.h"


#pragma pack(push, 4)   /* Unreal builds use 4-byte packing (/Zp4) */

inline void *operator new(unsigned int, void *Mem) { return Mem; }

class FString
{
public:
	TCHAR *Data;
	INT    ArrayNum;
	INT    ArrayMax;
	FString() : Data(0), ArrayNum(0), ArrayMax(0) {}
	~FString();                                       /* 0x48b0 */
};

class FArray
{
public:
	void *Data;
	INT   ArrayNum;
	INT   ArrayMax;
	FArray() : Data(0), ArrayNum(0), ArrayMax(0) {}
	~FArray()
	{
		if (Data)
		{
			GMalloc->Free(Data);
			Data = 0;
		}
		ArrayNum = ArrayMax = 0;
	}
	void Remove(INT Index, INT Count, INT ElementSize);
};

template <class T> class TArray : public FArray
{
public:
	TArray() {}
	~TArray();
};
template <class T> TArray<T>::~TArray()
{
	FArray::Remove(0, ArrayNum, sizeof(T));
}

struct UnnamedVertex_28 { BYTE Unknown00[0x28]; };   /* its array's destructor is 0xc0e20 */

/* 0x10a250: render-resource base constructor (vtable, cache id from a
 * global counter). LTCG gave it this in ESI. Its destructor is 0xa8cc0. */
extern unsigned __int64 GUnnamedCacheCounter_a250;
class UnnamedBase_a250
{
public:
	virtual void V00();
	TArray<UnnamedVertex_28> Items;  /* +0x04 */
	unsigned __int64 CacheId;        /* +0x10 */
	INT Revision;                    /* +0x18 */
	__declspec(noinline) UnnamedBase_a250()
	{
		CacheId = GUnnamedCacheCounter_a250++ * 0x100 + 0xe1;
		Revision = 0;
	}
};

class UnnamedObject_a730
{
public:
	virtual void V00(); virtual void V01(); virtual void V02(); virtual void V03();
	virtual void V04(); virtual void V05(); virtual void V06(); virtual void V07();
	virtual void V08(); virtual void V09(); virtual void V0a(); virtual void V0b();
	virtual void V0c(); virtual void V0d(); virtual void V0e(); virtual void V0f();
	virtual void V10(); virtual void V11(); virtual void V12(); virtual void V13();
	virtual void V14(); virtual void V15(); virtual void V16(); virtual void V17();
	virtual void V18(); virtual void V19(); virtual void V1a(); virtual void V1b();
	virtual void V1c(); virtual void V1d(); virtual void V1e(); virtual void V1f();
	virtual UBOOL Test80();                          /* vtable +0x80 */
};

struct UnnamedMember_a730
{
	INT A, B;
	UnnamedMember_a730() : A(0), B(0) {}
	~UnnamedMember_a730();
};

class __declspec(novtable) UnnamedResource_a730 : public UnnamedBase_a250
{
public:
	INT                  Unknown1c;
	UnnamedObject_a730  *Object;     /* +0x20 */
	DWORD                Flags;      /* +0x24 */
	INT                  Unknown28;
	INT                  Unknown2c;
	UnnamedMember_a730   Member;     /* +0x30 */

	UnnamedResource_a730(UnnamedObject_a730 *InObject, DWORD InFlags, INT In28, INT In2c);
};

/* 0x10a730 */
UnnamedResource_a730::UnnamedResource_a730(UnnamedObject_a730 *InObject, DWORD InFlags, INT In28, INT In2c)
	: Unknown1c(0), Object(InObject), Flags(InFlags), Unknown28(In28), Unknown2c(In2c)
{
	if (Object->Test80())
		Flags |= 0x80000;
	else
		Flags &= ~0x80000;
}

/* 0x10a7c0 / 0x10a7e0 */
class UnnamedStrings_a7c0
{
public:
	DWORD   Unknown00[5];
	FString S14;
	FString S20;
	FString S2c;
	__declspec(noinline) UnnamedStrings_a7c0() {}
	~UnnamedStrings_a7c0() {}
};

#pragma pack(pop)

/* Scaffolding for the link, not part of the unit. */
void Escape(void *);
void Driver_10a730(void *Mem, UnnamedObject_a730 *O, DWORD F, INT A, INT B)
{
	new (Mem) UnnamedResource_a730(O, F, A, B);
}
void Driver_10a7c0(void *Mem) { new (Mem) UnnamedStrings_a7c0; }
void Driver_10a7e0(UnnamedStrings_a7c0 *S) { S->~UnnamedStrings_a7c0(); }
