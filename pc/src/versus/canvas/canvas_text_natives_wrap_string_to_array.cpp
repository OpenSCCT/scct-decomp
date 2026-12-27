// Work item 0288: Versus RVA 0x100420, UCanvas::execWrapStringToArray
// (UnCanvas.cpp, Engine). Reads Text, the out array, the wrap width and an
// optional end-of-line string, then calls the wrapping helper at 0xfff80.
#include "../build.h"
#include "../../unreal_types.h"
#include "../object/property_globals.h"
#include "../lib/crt/kept_text.h"
#include "../math/core_math.h"
#include "../core/name.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../script/frame.h"


class UProperty;
class UFont;
class UCanvas;

// The default end-of-line text of the optional parameter (shared literal).

#include "canvas.h"

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_STR_OPTX(var, def) FString var(def); Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_TARRAY_REF(var, typ) TArray<typ> var##T; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    TArray<typ> *var = GPropAddr ? (TArray<typ> *)GPropAddr : &var##T;
#define P_FINISH Stack.Code++;

void UCanvas::execWrapStringToArray(FFrame &Stack, RESULT_DECL)
{
    P_GET_STR(Text);
    P_GET_TARRAY_REF(OutArray, FString);
    P_GET_FLOAT(dX);
    P_GET_STR_OPTX(EOL, WrapStringToArray_DefaultEOL);
    P_FINISH;
    WrapStringToArray(*Text, OutArray, dX, 0, EOL(0));
}
