// object.h -- UObject, the base class of everything the engine names, saves and collects
#ifndef VERSUS_OBJECT_OBJECT_H
#define VERSUS_OBJECT_OBJECT_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/unknown.h"
#include "../core/name.h"
#include "object_flags.h"
#include "../core/output_device.h"

struct FFrame;
struct FGuid;
struct FScriptDelegate;
struct FStateFrame;
struct FPreferencesInfo;
class FArchive;
class UClass;
class UFunction;
class UPackageMap;
class UProperty;
class UState;
class ULinkerLoad;

enum ENativeConstructor { EC_NativeConstructor };

class UObject : public FUnknown {
public:
    INT          Index;         // in GObjObjects
    UObject     *HashNext;      // the next object of the same hash bucket
    FStateFrame *StateFrame;    // the script state it is in, or 0
    ULinkerLoad *Linker;        // the package file it was loaded from, or 0
    INT          LinkerIndex;   // its export in that file
    UObject     *Outer;         // the object it is named inside, or 0
    DWORD        ObjectFlags;
    FName        Name;
    UClass      *Class;

    UObject() {}
    // Fills in an object that the program itself holds, a class for instance; the name is invented.
    void InitNative(ENativeConstructor, UClass *InClass, FName InName, FName InPackageName, DWORD InFlags);
    static void InternalConstructor(void *Mem);

    virtual ~UObject();
    virtual void ProcessEvent(UFunction *Function, void *Parms, void *Result = 0);
    virtual void ProcessDelegate(FName DelegateName, FScriptDelegate *Delegate, void *Parms, void *Result = 0);
    virtual void ProcessState(FLOAT DeltaSeconds);
    virtual UBOOL ProcessRemoteFunction(UFunction *Function, void *Parms, FFrame *Stack);
    virtual void PostLoad();
    virtual void Destroy();
    virtual void Serialize(FArchive &Ar);
    virtual UBOOL IsPendingKill();
    virtual INT GotoState(FName State);
    virtual UBOOL GotoLabel(FName Label);
    virtual void InitExecution();
    virtual void ShutdownAfterError();
    virtual void PostEditChange();
    virtual void CallFunction(FFrame &Stack, void *const Result, UFunction *Function);
    virtual UBOOL ScriptConsoleExec(const TCHAR *Cmd, FOutputDevice &Ar, UObject *Executor);
    virtual void Register();
    virtual void LanguageChange();
    virtual void NetDirty(UProperty *Property);

    static UClass PrivateStaticClass;
    static UClass *StaticClass() { return &PrivateStaticClass; }
    static FName StaticConfigName() { return NAME_System; }
    void StaticConstructor();

    DWORD GetIndex() const { return Index; }
    UObject *GetOuter() const { return Outer; }
    DWORD GetFlags() const { return ObjectFlags; }
    void SetFlags(DWORD NewFlags) { ObjectFlags |= NewFlags; }
    void ClearFlags(DWORD NewFlags) { ObjectFlags &= ~NewFlags; }
    FName GetFName() const { return Name; }
    const TCHAR *GetName() const { return *Name; }
    UClass *GetClass() const { return Class; }
    FStateFrame *GetStateFrame() const { return StateFrame; }
    ULinkerLoad *GetLinker() const { return Linker; }
    const TCHAR *GetPathName(UObject *StopOuter = 0, TCHAR *Text = 0) const;
    const TCHAR *GetFullName(TCHAR *Text = 0) const;

    // Defined in line where a class or a state frame is complete.
    UBOOL IsA(UClass *SomeBase) const;              // walks the super classes
    UBOOL IsKindOfClass(UClass *SomeBase) const;    // compares prime products (0x92b40); the name is invented
    UBOOL IsIn(UObject *SomeOuter) const;
    UBOOL IsProbing(FName ProbeName) const;         // whether the state lets the event through

    // Script functions and states.
    UBOOL IsInState(FName StateName) const;
    UObject *FindObjectField(FName InName, UBOOL Global = 0);
    UFunction *FindFunction(FName InName, UBOOL Global = 0);
    UFunction *FindFunctionChecked(FName InName, INT Global = 0);
    UState *FindState(FName InName);
    UObject *FindInStateOrClass(FName InName, INT Global);
    void ProcessInternal(FFrame &Stack, void *const Result);
    void eventBeginState();
    void eventEndState();

    // The life of one object.
    UBOOL ConditionalDestroy();                     // its body: object/object_destroy.h
    void ConditionalRegister();
    void ConditionalPostLoad();
    void ConditionalShutdownAfterError();
    void AddObject(INT InIndex);
    void HashObject();
    void UnhashObject(INT OuterIndex);
    void AddToRoot();
    void SetLinker(ULinkerLoad *InLinker, INT InLinkerIndex);
    void LoadConfig(UBOOL Propagate = 0, UClass *InClass = 0, const TCHAR *Filename = 0);
    void LoadLocalized();
    void SaveConfig(DWORD Flags = 0x4000 /* CPF_Config */, const TCHAR *Filename = 0, UBOOL Flush = 1);

    // All objects.
    static UBOOL GetInitialized() { return GObjInitialized; }
    static UObject *GetTransientPackage() { return GObjTransientPkg; }
    static UObject *GetIndexedObject(INT Index);
    static UBOOL IsValid(UObject *Object);
    static void StaticInit();
    static void StaticExit();
    static void StaticShutdownAfterError();
    static UBOOL StaticExec(const TCHAR *Cmd, FOutputDevice &Ar);
    static void ProcessRegistrants();
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, FName PackageName, FName GroupName,
        FName ObjectName, UBOOL ExactClass = 0);
    static UObject *StaticFindObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName,
        UBOOL ExactClass = 0);
    // StaticFindObject for an object of any class; the name is invented.
    static UObject *FindAnyObject(UObject *InOuter, FName PackageName, FName GroupName, FName ObjectName,
        UBOOL ExactClass);
    static UObject *StaticAllocateObject(UClass *ObjectClass, UObject *InOuter, FName InName = NAME_None,
        DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError, UObject *Ptr = 0,
        UObject *SubobjectRoot = 0);
    static UObject *StaticConstructObject(UClass *ObjectClass, UObject *InOuter, FName InName = NAME_None,
        DWORD SetFlags = 0, UObject *Template = 0, FOutputDevice *Error = GError, UObject *SubobjectRoot = 0);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, FName PackageName, FName GroupName,
        FName ObjectName, const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);
    static UObject *StaticLoadObject(UClass *ObjectClass, UObject *InOuter, const TCHAR *InName, const TCHAR *Filename,
        DWORD LoadFlags, UPackageMap *Sandbox);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, FName PackageName, FName GroupName,
        FName ObjectName, const TCHAR *Filename, DWORD LoadFlags, UPackageMap *Sandbox);
    static UClass *StaticLoadClass(UClass *BaseClass, UObject *InOuter, const TCHAR *InName, const TCHAR *Filename,
        DWORD LoadFlags, UPackageMap *Sandbox);
    static UObject *CreatePackage(UObject *InOuter, FName PackageName, FName GroupName, FName InName);
    static UObject *CreatePackage(UObject *InOuter, const TCHAR *InName);
    static UBOOL ResolveName(UObject *&InPackage, FName PackageName, FName GroupName, UBOOL Create, UBOOL Throw);
    static UBOOL ResolveName(UObject *&InPackage, const TCHAR *InName, TCHAR *OutName, UBOOL Create, UBOOL Throw);
    static UBOOL SavePackage(UObject *InOuter, UObject *Base, DWORD TopLevelFlags, const TCHAR *Filename,
        FOutputDevice *Error, ULinkerLoad *Conform);
    static ULinkerLoad *GetPackageLinker(UObject *InOuter, const TCHAR *InFilename, DWORD LoadFlags,
        UPackageMap *Sandbox, FGuid *CompatibleGuid, UBOOL *VersionMismatch, const TCHAR *Referencer);
    static void SafeLoadError(DWORD LoadFlags, const TCHAR *Error, const TCHAR *Format, ...);
    static void BeginLoad();
    static void EndLoad();
    static void ResetLoaders(UObject *InOuter, UBOOL DynamicOnly, UBOOL ForceLazyLoad);
    static void SerializeRootSet(FArchive &Ar, DWORD KeepFlags, DWORD RequiredFlags);
    static void CollectGarbage(DWORD KeepFlags);
    static void PurgeGarbage();
    static void InitProperties(BYTE *Data, INT DataCount, UClass *DefaultsClass, BYTE *Defaults, INT DefaultsCount,
        UObject *DestObject = 0, UObject *SuperObject = 0);
    static void ExitProperties(BYTE *Data, UClass *ObjectClass);
    static void GlobalSetProperty(const TCHAR *Value, UClass *ObjectClass, UProperty *Property, INT Offset,
        UBOOL Immediate);
    static void SetLanguage(const TCHAR *LangExt);
    static void CacheDrivers(UBOOL ForceRefresh);
    static void GetPreferences(TArray<FPreferencesInfo> &Results, const TCHAR *ParentCaption, UBOOL ForceRefresh);

    static UBOOL                    GObjInitialized;
    static UBOOL                    GObjNoRegister;
    static INT                      GObjBeginLoadCount;
    static INT                      GImportCount;
    static UObject                 *GObjTransientPkg;
    static UObject                 *GObjHash[4096];
    static TArray<UObject *>        GObjObjects;        // every object, by index
    static TArray<INT>              GObjAvailable;      // free indices
    static TArray<UObject *>        GObjRoot;           // objects that garbage collection starts from
    static TArray<UObject *>        GObjLoaded;
    static TArray<UObject *>        GObjRegistrants;
    static TArray<ULinkerLoad *>    GObjLoaders;
    static TArray<FPreferencesInfo> GObjPreferences;

    // Functions that scripts call by number.
    void execAbs(FFrame &Stack, void *const Result);
    void execAddEqual_ByteByte(FFrame &Stack, void *const Result);
    void execAddEqual_FloatFloat(FFrame &Stack, void *const Result);
    void execAddEqual_IntInt(FFrame &Stack, void *const Result);
    void execAddEqual_RotatorRotator(FFrame &Stack, void *const Result);
    void execAddEqual_VectorVector(FFrame &Stack, void *const Result);
    void execAdd_VectorVector(FFrame &Stack, void *const Result);
    void execArrayElement(FFrame &Stack, void *const Result);
    void execAsc(FFrame &Stack, void *const Result);
    void execAssert(FFrame &Stack, void *const Result);
    void execAt_StrStr(FFrame &Stack, void *const Result);
    void execBoolToByte(FFrame &Stack, void *const Result);
    void execBoolToInt(FFrame &Stack, void *const Result);
    void execBoolToString(FFrame &Stack, void *const Result);
    void execBoolVariable(FFrame &Stack, void *const Result);
    void execByteToString(FFrame &Stack, void *const Result);
    void execCaps(FFrame &Stack, void *const Result);
    void execCase(FFrame &Stack, void *const Result);
    void execChr(FFrame &Stack, void *const Result);
    void execClassContext(FFrame &Stack, void *const Result);
    void execComplementEqual_StrStr(FFrame &Stack, void *const Result);
    void execConcat_StrStr(FFrame &Stack, void *const Result);
    void execContext(FFrame &Stack, void *const Result);
    void execCross_VectorVector(FFrame &Stack, void *const Result);
    void execDefaultVariable(FFrame &Stack, void *const Result);
    void execDelegateFunction(FFrame &Stack, void *const Result);
    void execDelegateProperty(FFrame &Stack, void *const Result);
    void execDisable(FFrame &Stack, void *const Result);
    void execDivideEqual_FloatFloat(FFrame &Stack, void *const Result);
    void execDivideEqual_IntFloat(FFrame &Stack, void *const Result);
    void execDivideEqual_RotatorFloat(FFrame &Stack, void *const Result);
    void execDivideEqual_VectorFloat(FFrame &Stack, void *const Result);
    void execDivide_VectorFloat(FFrame &Stack, void *const Result);
    void execDynArrayElement(FFrame &Stack, void *const Result);
    void execDynArrayInsert(FFrame &Stack, void *const Result);
    void execDynArrayLength(FFrame &Stack, void *const Result);
    void execDynArrayRemove(FFrame &Stack, void *const Result);
    void execDynamicCast(FFrame &Stack, void *const Result);
    void execDynamicLoadObject_Fname(FFrame &Stack, void *const Result);
    void execEatString(FFrame &Stack, void *const Result);
    void execEnable(FFrame &Stack, void *const Result);
    void execEndFunctionParms(FFrame &Stack, void *const Result);
    void execEqualEqual_StrStr(FFrame &Stack, void *const Result);
    void execFMin(FFrame &Stack, void *const Result);
    void execFinalFunction(FFrame &Stack, void *const Result);
    void execFloatToByte(FFrame &Stack, void *const Result);
    void execFloatToInt(FFrame &Stack, void *const Result);
    void execFloatToString(FFrame &Stack, void *const Result);
    void execGetAxes(FFrame &Stack, void *const Result);
    void execGetEnum(FFrame &Stack, void *const Result);
    void execGetPackedHW(FFrame &Stack, void *const Result);
    void execGetPackedLW(FFrame &Stack, void *const Result);
    void execGetPropertyText(FFrame &Stack, void *const Result);
    void execGetStateName(FFrame &Stack, void *const Result);
    void execGetUnAxes(FFrame &Stack, void *const Result);
    void execGlobalFunction(FFrame &Stack, void *const Result);
    void execGotoLabel(FFrame &Stack, void *const Result);
    void execGotoState(FFrame &Stack, void *const Result);
    void execGreaterEqual_StrStr(FFrame &Stack, void *const Result);
    void execGreaterGreater_VectorRotator(FFrame &Stack, void *const Result);
    void execGreater_StrStr(FFrame &Stack, void *const Result);
    void execInStr(FFrame &Stack, void *const Result);
    void execInstanceVariable(FFrame &Stack, void *const Result);
    void execIntToByte(FFrame &Stack, void *const Result);
    void execIntToFloat(FFrame &Stack, void *const Result);
    void execIntToString(FFrame &Stack, void *const Result);
    void execInvert(FFrame &Stack, void *const Result);
    void execIsInState(FFrame &Stack, void *const Result);
    void execLeft(FFrame &Stack, void *const Result);
    void execLen(FFrame &Stack, void *const Result);
    void execLessEqual_StrStr(FFrame &Stack, void *const Result);
    void execLessLess_VectorRotator(FFrame &Stack, void *const Result);
    void execLess_StrStr(FFrame &Stack, void *const Result);
    void execLet(FFrame &Stack, void *const Result);
    void execLetBool(FFrame &Stack, void *const Result);
    void execLetDelegate(FFrame &Stack, void *const Result);
    void execListClass(FFrame &Stack, void *const Result);
    void execLocalVariable(FFrame &Stack, void *const Result);
    void execLocalize(FFrame &Stack, void *const Result);
    void execLog(FFrame &Stack, void *const Result);
    void execMetaCast(FFrame &Stack, void *const Result);
    void execMid(FFrame &Stack, void *const Result);
    void execMirrorVectorByNormal(FFrame &Stack, void *const Result);
    void execMultiplyEqual_FloatFloat(FFrame &Stack, void *const Result);
    void execMultiplyEqual_IntFloat(FFrame &Stack, void *const Result);
    void execMultiplyEqual_RotatorFloat(FFrame &Stack, void *const Result);
    void execMultiplyEqual_VectorFloat(FFrame &Stack, void *const Result);
    void execMultiplyEqual_VectorVector(FFrame &Stack, void *const Result);
    void execMultiply_FloatVector(FFrame &Stack, void *const Result);
    void execMultiply_VectorFloat(FFrame &Stack, void *const Result);
    void execMultiply_VectorVector(FFrame &Stack, void *const Result);
    void execNameToString(FFrame &Stack, void *const Result);
    void execNativeParm(FFrame &Stack, void *const Result);
    void execNew(FFrame &Stack, void *const Result);
    void execNormal(FFrame &Stack, void *const Result);
    void execNotEqual_StrStr(FFrame &Stack, void *const Result);
    void execNotEqual_VectorVector(FFrame &Stack, void *const Result);
    void execObjGarbage(FFrame &Stack, void *const Result);
    void execObjectToBool(FFrame &Stack, void *const Result);
    void execObjectToString(FFrame &Stack, void *const Result);
    void execOrthoRotation(FFrame &Stack, void *const Result);
    void execPSX2DNASProgress(FFrame &Stack, void *const Result);
    void execPSX2McCheckPort(FFrame &Stack, void *const Result);
    void execPSX2NetCnfGetCombination(FFrame &Stack, void *const Result);
    void execPSX2NetCnfGetCombinationList(FFrame &Stack, void *const Result);
    void execPSX2NetCtlGetStatus(FFrame &Stack, void *const Result);
    void execPackHW(FFrame &Stack, void *const Result);
    void execPackLW(FFrame &Stack, void *const Result);
    void execPackW(FFrame &Stack, void *const Result);
    void execQuatFindBetween(FFrame &Stack, void *const Result);
    void execQuatFromAxisAndAngle(FFrame &Stack, void *const Result);
    void execQuatInvert(FFrame &Stack, void *const Result);
    void execQuatProduct(FFrame &Stack, void *const Result);
    void execQuatRotateVector(FFrame &Stack, void *const Result);
    void execRight(FFrame &Stack, void *const Result);
    void execRotatorToBool(FFrame &Stack, void *const Result);
    void execRotatorToString(FFrame &Stack, void *const Result);
    void execRotatorToVector(FFrame &Stack, void *const Result);
    void execSaveConfig(FFrame &Stack, void *const Result);
    void execSmerp(FFrame &Stack, void *const Result);
    void execStaticSaveConfig(FFrame &Stack, void *const Result);
    void execStringConst(FFrame &Stack, void *const Result);
    void execStringToBool(FFrame &Stack, void *const Result);
    void execStringToByte(FFrame &Stack, void *const Result);
    void execStringToFloat(FFrame &Stack, void *const Result);
    void execStringToInt(FFrame &Stack, void *const Result);
    void execStringToRotator(FFrame &Stack, void *const Result);
    void execStringToVector(FFrame &Stack, void *const Result);
    void execStructCmpEq(FFrame &Stack, void *const Result);
    void execStructCmpNe(FFrame &Stack, void *const Result);
    void execStructMember(FFrame &Stack, void *const Result);
    void execSubtractEqual_ByteByte(FFrame &Stack, void *const Result);
    void execSubtractEqual_FloatFloat(FFrame &Stack, void *const Result);
    void execSubtractEqual_IntInt(FFrame &Stack, void *const Result);
    void execSubtractEqual_RotatorRotator(FFrame &Stack, void *const Result);
    void execSubtractEqual_VectorVector(FFrame &Stack, void *const Result);
    void execSubtract_PreVector(FFrame &Stack, void *const Result);
    void execSubtract_VectorVector(FFrame &Stack, void *const Result);
    void execSwitch(FFrame &Stack, void *const Result);
    void execTurnAroundAxis(FFrame &Stack, void *const Result);
    void execUndefined(FFrame &Stack, void *const Result);
    void execVRand(FFrame &Stack, void *const Result);
    void execVectorToBool(FFrame &Stack, void *const Result);
    void execVectorToRotator(FFrame &Stack, void *const Result);
    void execVectorToString(FFrame &Stack, void *const Result);
    void execVirtualFunction(FFrame &Stack, void *const Result);
    void execWarn(FFrame &Stack, void *const Result);
};

#endif // VERSUS_CORE_UOBJECT_H
