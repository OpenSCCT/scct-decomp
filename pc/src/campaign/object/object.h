// object.h -- UObject, the base class of everything the engine names, saves and collects
#ifndef CAMPAIGN_OBJECT_OBJECT_H
#define CAMPAIGN_OBJECT_OBJECT_H

#define UNREAL_OBJECT_H                 // this header takes the place of unreal_object.h

#include "../../unreal_types.h"
#include "name.h"
#include "object_flags.h"
#include "../core/archive.h"
#include "../core/output_device.h"

struct FFrame;
struct FGuid;
struct FPreferencesInfo;
struct FRegistryObjectInfo;
struct FStateFrame;
class FArchive;
class UClass;
class UFunction;
class ULinkerLoad;
class UProperty;
class UState;

// As the owner of an object that is looked for: any package
#define ANY_PACKAGE ((UObject *)-1)

// UObject::StaticLoadObject flags. The names are open where no text of the binary shows the effect.
enum ELoadFlags {
    LOAD_None   = 0x0000,
    LOAD_NoFail = 0x0001,       // unproved
    LOAD_NoWarn = 0x0002,
    LOAD_Throw  = 0x0008,       // unproved
    LOAD_Verify = 0x0010,       // only whether the object exists
    LOAD_Quiet  = 0x2000
};

// A script native reads its parameters from the bytecode and writes its result.
#define RESULT_DECL void *const Result
#define DECLARE_NATIVE(Name) void Name(FFrame &Stack, RESULT_DECL);

// The COM-style root of UObject: three __stdcall methods at the head of every object vtable.
class FUnknown {
public:
    virtual DWORD __stdcall QueryInterface(const FGuid &RefIID, void **InterfacePtr);
    virtual DWORD __stdcall AddRef();
    virtual DWORD __stdcall Release();
};

// Marks the constructors of objects that the program itself holds.
enum ENativeConstructor { EC_NativeConstructor };

// Core.Object: 0x28 bytes, 24 virtual functions (table at 0x11132568)
class UObject : public FUnknown {
public:
    UObject();                                     // 0x3d7930: sets no member, the memory is filled before
    // Both names are kept as text until the name table exists.
    UObject(ENativeConstructor, const TCHAR *InName, const TCHAR *InPackageName, DWORD InFlags);     // 0x3d7950

    virtual ~UObject();                             // 0x3dccf0 deletes
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);          // 4: 0x3f4a90
    virtual void ProcessState(FLOAT DeltaSeconds);                                          // 5: 0x3ee460, empty
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);   // 6: 0x3ee470, 0
    virtual void Modify();                          // 7: 0x3d7ac0, keeps an RF_Transactional object for undoing
    virtual void PostLoad();                        // 8: 0x3d79f0
    virtual void Destroy();                         // 9: 0x3d8ea0
    virtual void Serialize(FArchive &Ar);           // 10: 0x3d9030
    virtual UBOOL IsPendingKill();                  // 11: 0
    virtual INT GotoState(FName State, INT Option2 = 0);                                    // 12: 0x3f51b0
    // 13: 0x3ee8a0. Jumps to a label of the state code. The other two parameters are not identified.
    virtual UBOOL GotoLabel(FName Label, INT Option2, INT Option3);
    virtual void InitExecution();                   // 14: 0x3d7ae0
    virtual void ShutdownAfterError();              // 15: empty
    virtual void PostEditChange();                  // 16: 0x3d6ae0
    virtual void PostPropEditChange(FName ChangedProp);     // 17: empty
    virtual void CallFunction(FFrame &Stack, RESULT_DECL, UFunction *Function);             // 18: 0x3f4890
    virtual UBOOL ScriptConsoleExec(const TCHAR *Cmd, FOutputDevice &Ar, UObject *Executor);    // 19: 0x3db320
    virtual void Register();                        // 20: 0x3dfeb0
    virtual void LanguageChange();                  // 21: 0x3db910
    virtual INT GetPropertiesSize();                // 22: 0; a structure gives the size of its instances
    virtual INT VirtualSlot23();                    // 0

    INT          Index;         // in GObjObjects, or -1
    UObject     *HashNext;      // the next object of the same hash bucket
    FStateFrame *StateFrame;    // the script state it is in, or 0
    ULinkerLoad *Linker;        // the package file it was loaded from, or 0
    INT          LinkerIndex;   // its export in that file
    UObject     *Outer;         // the object it is named inside, or 0
    DWORD        ObjectFlags;   // EObjectFlags
    FName        Name;
    UClass      *Class;

    static UClass *PrivateStaticClass;              // 0x1131204c
    static UClass *GetPrivateStaticClassUObject(const TCHAR *InPackage);    // 0x3d9340
    static void InitializePrivateStaticClassUObject();                      // 0x3d7ba0
    static void GetRegistryObjects(TArray<FRegistryObjectInfo> &Results, UClass *Class, UClass *MetaClass,
                                   UBOOL ForceRefresh);                     // 0x3de8f0
    static void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *ParentCaption,
                               UBOOL ForceRefresh);                         // 0x3dea40
    static void GlobalSetProperty(const TCHAR *Value, UClass *Class, UProperty *Property, INT Offset,
                                  UBOOL Immediate);                         // 0x3df7c0
    static UClass *StaticClass()
    {
        if (!PrivateStaticClass) {
            PrivateStaticClass = GetPrivateStaticClassUObject(L"Core");
            InitializePrivateStaticClassUObject();
        }
        return PrivateStaticClass;
    }

    DWORD GetIndex() const { return Index; }
    UObject *GetOuter() const { return Outer; }
    DWORD GetFlags() const { return ObjectFlags; }
    void SetFlags(DWORD NewFlags) { ObjectFlags |= NewFlags; }
    void ClearFlags(DWORD NewFlags) { ObjectFlags &= ~NewFlags; }
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const;                   // 0x7eb0
    UClass *GetClass() const { return Class; }
    FStateFrame *GetStateFrame() const { return StateFrame; }
    ULinkerLoad *GetLinker() const { return Linker; }
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;    // 0x3d8f20
    const TCHAR *GetFullName(TCHAR *Text = 0) const;                            // unproved

    // Defined in line where a class or a state frame is complete.
    UBOOL IsA(UClass *SomeBase) const;              // class.h
    UBOOL IsIn(UObject *SomeOuter) const;           // unproved
    UBOOL IsProbing(FName ProbeName) const;         // script/script_frame.h

    // Script functions and states.
    UBOOL IsInState(const FName &StateName) const;                              // 0x3d72b0
    FName GetStateName() const;                                                 // 0x3ee180
    UObject *FindObjectField(FName InName, UBOOL Global = 0);
    UFunction *FindFunction(FName InName, UBOOL Global = 0);
    UFunction *FindFunctionChecked(FName InName, UBOOL Global = 0);
    UState *FindState(FName InName);
    FLOAT Bias(FLOAT B, FLOAT T);                               // 0x3ee480
    FLOAT RandBias(FLOAT BiasValue, FLOAT MaxValue);            // 0x3ee590
    FLOAT Gain(FLOAT G, FLOAT T);                               // 0x3ee680
    void ProcessInternal(FFrame &Stack, RESULT_DECL);
    void eventBeginState();
    void eventEndState();

    // The life of one object.
    INT ConditionalDestroy();                       // marks it, then calls Destroy; every destructor calls it
    void ConditionalRegister();
    void ConditionalPostLoad();
    void ConditionalShutdownAfterError();
    UBOOL IsValid();                                // 0x3d79c0: whether it is an entry of GObjObjects
    void AddObject(INT InIndex);
    void HashObject();
    void UnhashObject(INT OuterIndex);
    void AddToRoot();
    void SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex);
    void InitClassDefaultObject(UClass *InClass, UBOOL Option2 = 0);           // 0x3db8b0, name invented
    static void ExitProperties(BYTE *Data, UClass *InClass);                    // 0x3d6b20, name invented
    void LoadConfig(UBOOL Propagate = 0, UClass *InClass = 0, const TCHAR *Filename = 0);
    void LoadLocalized(UBOOL Propagate = 0, UClass *InClass = 0);               // unproved
    void SaveConfig(DWORD Flags = 0x1000, const TCHAR *Filename = 0);

    // All objects.
    static UBOOL GetInitialized() { return GObjInitialized; }
    static UObject *GetTransientPackage();                      // 0x3d6fb0, always a call
    static UObject *GetIndexedObject(INT Index);
    static void StaticInit();
    static void StaticExit();
    static void StaticShutdownAfterError();
    static UBOOL StaticExec(const TCHAR *Cmd, FOutputDevice &Ar);
    static void ProcessRegistrants();
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName, UBOOL ExactClass = 0);
    // 0x3e03a0. The memory of a new object: at Ptr if that is given, over an object of the same name if there is
    // one. It holds a copy of Template or of the class defaults.
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName = NAME_None,
                                         DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError,
                                         UObject *Ptr = 0, UObject *SuperObject = 0);
    // 0x3e0700. Allocates an object and runs the constructor of its class.
    static UObject *StaticConstructObject(UClass *ObjectClass, UObject *InOuter, FName InName = NAME_None,
                                          DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError,
                                          UObject *SuperObject = 0);
    // 0x3db740. Fills the memory of an object with a copy of Defaults, or of the defaults of DefaultsClass.
    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults, INT DefaultsCount,
                               UObject *DestObject = 0, UBOOL KeepsOwn = 0);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName, const TCHAR *Filename,
                                     DWORD LoadFlags, void *Sandbox);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, const TCHAR *InName, const TCHAR *Filename,
                                   DWORD LoadFlags, void *Sandbox);
    static const TCHAR *GetLanguage();                          // 0x3d7250
    static UObject *CreatePackage(UObject *InOuter, const TCHAR *InName);
    static void ResetConfig(UClass *ObjectClass, const TCHAR *Section, INT Option3);
    static void BeginLoad();
    static void EndLoad();
    static void CollectGarbage(DWORD KeepFlags);
    static void PurgeGarbage();

    static UBOOL                 GObjInitialized;
    static UBOOL                 GObjNoRegister;
    static INT                   GObjBeginLoadCount;
    static INT                   GImportCount;
    static UObject              *GObjTransientPkg;
    static UObject              *GObjHash[4096];        // 0x1130dfe0
    static TArray<UObject *>     GObjObjects;           // 0x11312084: every object, by index
    static TArray<INT>           GObjAvailable;         // 0x11312090: free indices
    static TArray<UObject *>     GObjRoot;              // objects that garbage collection starts from
    static TArray<UObject *>     GObjLoaded;
    static TArray<UObject *>     GObjRegistrants;
    static TArray<ULinkerLoad *> GObjLoaders;

    // Functions that scripts call by number.
    DECLARE_NATIVE(execAbs)
    DECLARE_NATIVE(execAcos)
    DECLARE_NATIVE(execAddAdd_Byte)
    DECLARE_NATIVE(execAddAdd_Int)
    DECLARE_NATIVE(execAddAdd_PreByte)
    DECLARE_NATIVE(execAddAdd_PreInt)
    DECLARE_NATIVE(execAddEqual_ByteByte)
    DECLARE_NATIVE(execAddEqual_FloatFloat)
    DECLARE_NATIVE(execAddEqual_IntInt)
    DECLARE_NATIVE(execAddEqual_RotatorRotator)
    DECLARE_NATIVE(execAddEqual_VectorVector)
    DECLARE_NATIVE(execAdd_FloatFloat)
    DECLARE_NATIVE(execAdd_IntInt)
    DECLARE_NATIVE(execAdd_RotatorRotator)
    DECLARE_NATIVE(execAdd_VectorVector)
    DECLARE_NATIVE(execAndAnd_BoolBool)
    DECLARE_NATIVE(execAnd_IntInt)
    DECLARE_NATIVE(execAsc)
    DECLARE_NATIVE(execAsin)
    DECLARE_NATIVE(execAssert)
    DECLARE_NATIVE(execAt_StrStr)
    DECLARE_NATIVE(execAtan)
    DECLARE_NATIVE(execBias)
    DECLARE_NATIVE(execBoolToString)
    DECLARE_NATIVE(execBoolVariable)
    DECLARE_NATIVE(execByteToString)
    DECLARE_NATIVE(execCaps)
    DECLARE_NATIVE(execCase)
    DECLARE_NATIVE(execChr)
    DECLARE_NATIVE(execClamp)
    DECLARE_NATIVE(execClassContext)
    DECLARE_NATIVE(execClassIsChildOf)
    DECLARE_NATIVE(execComplementEqual_FloatFloat)
    DECLARE_NATIVE(execComplementEqual_StringString)
    DECLARE_NATIVE(execComplement_PreInt)
    DECLARE_NATIVE(execContext)
    DECLARE_NATIVE(execCos)
    DECLARE_NATIVE(execCross_VectorVector)
    DECLARE_NATIVE(execDampFloat)
    DECLARE_NATIVE(execDampInt)
    DECLARE_NATIVE(execDampVec)
    DECLARE_NATIVE(execDefaultVariable)
    DECLARE_NATIVE(execDivideEqual_ByteByte)
    DECLARE_NATIVE(execDivideEqual_FloatFloat)
    DECLARE_NATIVE(execDivideEqual_IntFloat)
    DECLARE_NATIVE(execDivideEqual_RotatorFloat)
    DECLARE_NATIVE(execDivideEqual_VectorFloat)
    DECLARE_NATIVE(execDivide_FloatFloat)
    DECLARE_NATIVE(execDivide_IntInt)
    DECLARE_NATIVE(execDivide_RotatorFloat)
    DECLARE_NATIVE(execDivide_VectorFloat)
    DECLARE_NATIVE(execDot_VectorVector)
    DECLARE_NATIVE(execDynArrayLength)
    DECLARE_NATIVE(execDynamicCast)
    DECLARE_NATIVE(execDynamicLoadObject)
    DECLARE_NATIVE(execEatString)
    DECLARE_NATIVE(execEndFunctionParms)
    DECLARE_NATIVE(execEqualEqual_BoolBool)
    DECLARE_NATIVE(execEqualEqual_FloatFloat)
    DECLARE_NATIVE(execEqualEqual_IntInt)
    DECLARE_NATIVE(execEqualEqual_NameName)
    DECLARE_NATIVE(execEqualEqual_ObjectObject)
    DECLARE_NATIVE(execEqualEqual_RotatorRotator)
    DECLARE_NATIVE(execEqualEqual_StringString)
    DECLARE_NATIVE(execEqualEqual_VectorVector)
    DECLARE_NATIVE(execExp)
    DECLARE_NATIVE(execFClamp)
    DECLARE_NATIVE(execFMax)
    DECLARE_NATIVE(execFMin)
    DECLARE_NATIVE(execFRand)
    DECLARE_NATIVE(execFinalFunction)
    DECLARE_NATIVE(execFindObject)
    DECLARE_NATIVE(execFloatToString)
    DECLARE_NATIVE(execGain)
    DECLARE_NATIVE(execGetAxes)
    DECLARE_NATIVE(execGetStateName)
    DECLARE_NATIVE(execGetUnAxes)
    DECLARE_NATIVE(execGlobalFunction)
    DECLARE_NATIVE(execGotoLabel)
    DECLARE_NATIVE(execGreaterEqual_FloatFloat)
    DECLARE_NATIVE(execGreaterEqual_IntInt)
    DECLARE_NATIVE(execGreaterEqual_StringString)
    DECLARE_NATIVE(execGreaterGreaterGreater_IntInt)
    DECLARE_NATIVE(execGreaterGreater_IntInt)
    DECLARE_NATIVE(execGreaterGreater_VectorRotator)
    DECLARE_NATIVE(execGreater_FloatFloat)
    DECLARE_NATIVE(execGreater_IntInt)
    DECLARE_NATIVE(execGreater_StringString)
    DECLARE_NATIVE(execInStr)
    DECLARE_NATIVE(execInstanceVariable)
    DECLARE_NATIVE(execIntToString)
    DECLARE_NATIVE(execInvert)
    DECLARE_NATIVE(execIsA)
    DECLARE_NATIVE(execIsInState)
    DECLARE_NATIVE(execIterator)
    DECLARE_NATIVE(execJumpIfNot)
    DECLARE_NATIVE(execLeft)
    DECLARE_NATIVE(execLen)
    DECLARE_NATIVE(execLerp)
    DECLARE_NATIVE(execLessEqual_FloatFloat)
    DECLARE_NATIVE(execLessEqual_IntInt)
    DECLARE_NATIVE(execLessEqual_StringString)
    DECLARE_NATIVE(execLessLess_IntInt)
    DECLARE_NATIVE(execLessLess_VectorRotator)
    DECLARE_NATIVE(execLess_FloatFloat)
    DECLARE_NATIVE(execLess_IntInt)
    DECLARE_NATIVE(execLess_StringString)
    DECLARE_NATIVE(execLetBool)
    DECLARE_NATIVE(execLocalFRand)
    DECLARE_NATIVE(execLocalVariable)
    DECLARE_NATIVE(execLog)
    DECLARE_NATIVE(execLoge)
    DECLARE_NATIVE(execMax)
    DECLARE_NATIVE(execMetaCast)
    DECLARE_NATIVE(execMid)
    DECLARE_NATIVE(execMin)
    DECLARE_NATIVE(execMirrorVectorByNormal)
    DECLARE_NATIVE(execMultiplyEqual_ByteByte)
    DECLARE_NATIVE(execMultiplyEqual_FloatFloat)
    DECLARE_NATIVE(execMultiplyEqual_IntFloat)
    DECLARE_NATIVE(execMultiplyEqual_RotatorFloat)
    DECLARE_NATIVE(execMultiplyEqual_VectorFloat)
    DECLARE_NATIVE(execMultiplyEqual_VectorVector)
    DECLARE_NATIVE(execMultiplyMultiply_FloatFloat)
    DECLARE_NATIVE(execMultiply_FloatFloat)
    DECLARE_NATIVE(execMultiply_FloatRotator)
    DECLARE_NATIVE(execMultiply_FloatVector)
    DECLARE_NATIVE(execMultiply_IntInt)
    DECLARE_NATIVE(execMultiply_RotatorFloat)
    DECLARE_NATIVE(execMultiply_VectorFloat)
    DECLARE_NATIVE(execMultiply_VectorVector)
    DECLARE_NATIVE(execNameToString)
    DECLARE_NATIVE(execNativeParm)
    DECLARE_NATIVE(execNormal)
    DECLARE_NATIVE(execNotEqual_BoolBool)
    DECLARE_NATIVE(execNotEqual_FloatFloat)
    DECLARE_NATIVE(execNotEqual_IntInt)
    DECLARE_NATIVE(execNotEqual_NameName)
    DECLARE_NATIVE(execNotEqual_ObjectObject)
    DECLARE_NATIVE(execNotEqual_RotatorRotator)
    DECLARE_NATIVE(execNotEqual_StringString)
    DECLARE_NATIVE(execNotEqual_VectorVector)
    DECLARE_NATIVE(execNot_PreBool)
    DECLARE_NATIVE(execNothing)
    DECLARE_NATIVE(execObjectToString)
    DECLARE_NATIVE(execOrOr_BoolBool)
    DECLARE_NATIVE(execOr_IntInt)
    DECLARE_NATIVE(execPercent_FloatFloat)
    DECLARE_NATIVE(execPow)
    DECLARE_NATIVE(execRand)
    DECLARE_NATIVE(execRandBias)
    DECLARE_NATIVE(execResetConfig)
    DECLARE_NATIVE(execRight)
    DECLARE_NATIVE(execRotRand)
    DECLARE_NATIVE(execRotatorToBool)
    DECLARE_NATIVE(execRotatorToString)
    DECLARE_NATIVE(execRotatorToVector)
    DECLARE_NATIVE(execSaveConfig)
    DECLARE_NATIVE(execSin)
    DECLARE_NATIVE(execSmerp)
    DECLARE_NATIVE(execSqrt)
    DECLARE_NATIVE(execSquare)
    DECLARE_NATIVE(execStaticSaveConfig)
    DECLARE_NATIVE(execStringConst)
    DECLARE_NATIVE(execStringToBool)
    DECLARE_NATIVE(execStringToByte)
    DECLARE_NATIVE(execStringToFloat)
    DECLARE_NATIVE(execStringToInt)
    DECLARE_NATIVE(execStringToRotator)
    DECLARE_NATIVE(execStringToVector)
    DECLARE_NATIVE(execStructCmpEq)
    DECLARE_NATIVE(execStructCmpNe)
    DECLARE_NATIVE(execSubtractEqual_ByteByte)
    DECLARE_NATIVE(execSubtractEqual_FloatFloat)
    DECLARE_NATIVE(execSubtractEqual_IntInt)
    DECLARE_NATIVE(execSubtractEqual_RotatorRotator)
    DECLARE_NATIVE(execSubtractEqual_VectorVector)
    DECLARE_NATIVE(execSubtractSubtract_Byte)
    DECLARE_NATIVE(execSubtractSubtract_Int)
    DECLARE_NATIVE(execSubtractSubtract_PreByte)
    DECLARE_NATIVE(execSubtractSubtract_PreInt)
    DECLARE_NATIVE(execSubtract_FloatFloat)
    DECLARE_NATIVE(execSubtract_IntInt)
    DECLARE_NATIVE(execSubtract_PreFloat)
    DECLARE_NATIVE(execSubtract_PreInt)
    DECLARE_NATIVE(execSubtract_PreVector)
    DECLARE_NATIVE(execSubtract_RotatorRotator)
    DECLARE_NATIVE(execSubtract_VectorVector)
    DECLARE_NATIVE(execTan)
    DECLARE_NATIVE(execUnicodeStringConst)
    DECLARE_NATIVE(execVRand)
    DECLARE_NATIVE(execVSize)
    DECLARE_NATIVE(execVSize2D)
    DECLARE_NATIVE(execVectorToBool)
    DECLARE_NATIVE(execVectorToRotator)
    DECLARE_NATIVE(execVectorToString)
    DECLARE_NATIVE(execVirtualFunction)
    DECLARE_NATIVE(execWarn)
    DECLARE_NATIVE(execXorXor_BoolBool)
    DECLARE_NATIVE(execXor_IntInt)

    // Bytecode tokens under their names in the Versus executable, unproved.
    DECLARE_NATIVE(execArrayElement)
    DECLARE_NATIVE(execBoolToByte)
    DECLARE_NATIVE(execBoolToInt)
    DECLARE_NATIVE(execDisable)
    DECLARE_NATIVE(execDynArrayElement)
    DECLARE_NATIVE(execDynArrayInsert)
    DECLARE_NATIVE(execDynArrayRemove)
    DECLARE_NATIVE(execEnable)
    DECLARE_NATIVE(execFloatToByte)
    DECLARE_NATIVE(execFloatToInt)
    DECLARE_NATIVE(execGetEnum)
    DECLARE_NATIVE(execGetPackedHW)
    DECLARE_NATIVE(execGetPackedLW)
    DECLARE_NATIVE(execGetPropertyText)
    DECLARE_NATIVE(execGotoState)
    DECLARE_NATIVE(execIntToByte)
    DECLARE_NATIVE(execIntToFloat)
    DECLARE_NATIVE(execLet)
    DECLARE_NATIVE(execListClass)
    DECLARE_NATIVE(execLocalize)
    DECLARE_NATIVE(execNew)
    DECLARE_NATIVE(execObjGarbage)
    DECLARE_NATIVE(execObjectToBool)
    DECLARE_NATIVE(execOrthoRotation)
    DECLARE_NATIVE(execPackHW)
    DECLARE_NATIVE(execPackLW)
    DECLARE_NATIVE(execPackW)
    DECLARE_NATIVE(execStructMember)
    DECLARE_NATIVE(execSwitch)
    DECLARE_NATIVE(execAt_StringString)
    DECLARE_NATIVE(execBoolToFloat)
    DECLARE_NATIVE(execByteConst)
    DECLARE_NATIVE(execByteToBool)
    DECLARE_NATIVE(execByteToFloat)
    DECLARE_NATIVE(execByteToInt)
    DECLARE_NATIVE(execConcat_StringString)
    DECLARE_NATIVE(execFalse)
    DECLARE_NATIVE(execFloatConst)
    DECLARE_NATIVE(execFloatToBool)
    DECLARE_NATIVE(execIntConst)
    DECLARE_NATIVE(execIntConstByte)
    DECLARE_NATIVE(execIntOne)
    DECLARE_NATIVE(execIntToBool)
    DECLARE_NATIVE(execIntZero)
    DECLARE_NATIVE(execJump)
    DECLARE_NATIVE(execNameConst)
    DECLARE_NATIVE(execNameToBool)
    DECLARE_NATIVE(execNoObject)
    DECLARE_NATIVE(execNormalize)
    DECLARE_NATIVE(execObjectConst)
    DECLARE_NATIVE(execSelf)
    DECLARE_NATIVE(execStop)
    DECLARE_NATIVE(execTrue)
    DECLARE_NATIVE(execVectorConst)
    DECLARE_NATIVE(execTurnAroundAxis)
    DECLARE_NATIVE(execUndefined)
    DECLARE_NATIVE(execDebugInfo)
};

// A class of package Package whose class object is created on first use.
#define DECLARE_LAZY_CLASS_IN(Name, Package)                                    \
    static UClass *PrivateStaticClass;                                          \
    static UClass *GetPrivateStaticClass##Name(const TCHAR *InPackage);         \
    static void InitializePrivateStaticClass##Name();                           \
    static UClass *StaticClass()                                                \
    {                                                                           \
        if (!PrivateStaticClass) {                                              \
            PrivateStaticClass = GetPrivateStaticClass##Name(Package);          \
            InitializePrivateStaticClass##Name();                               \
        }                                                                       \
        return PrivateStaticClass;                                              \
    }                                                                           \
    /* An archive stores a pointer to an object of any class the same way. */   \
    friend FArchive &operator<<(FArchive &Ar, Name *&Object) { return Ar << *(UObject **)&Object; } \
    /* new(Outer, Name, Flags) makes an object of the class. */                 \
    void *operator new(unsigned int, UObject *InOuter, FName InName = NAME_None, DWORD SetFlags = 0) \
    {                                                                           \
        return StaticAllocateObject(StaticClass(), InOuter, InName, SetFlags);  \
    }                                                                           \
    /* Constructs an object over memory that holds its defaults. */             \
    void *operator new(unsigned int, void *Place) { return Place; }

// A class of the Engine package whose class object is created on first use.
#define DECLARE_LAZY_CLASS(Name) DECLARE_LAZY_CLASS_IN(Name, L"Engine")

#endif // CAMPAIGN_OBJECT_OBJECT_H
