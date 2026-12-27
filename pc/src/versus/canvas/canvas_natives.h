// canvas_natives.h -- the script side of Engine.Canvas as its natives use it
#ifndef VERSUS_CANVAS_CANVAS_NATIVES_H
#define VERSUS_CANVAS_CANVAS_NATIVES_H

#include "../build.h"
#include "../../unreal_types.h"
#include "../core/name.h"
#include "../core/output_device.h"
#include "../object/property_globals.h"
#include "../math/core_math.h"
#include "../object/object.h"
#include "../core/containers.h"
#include "../script/frame.h"


class UProperty;
class UFont;
class UMaterial;
class UCanvas;

template <class T> inline T Max(const T A, const T B) { return A >= B ? A : B; }

#include "canvas.h"

#define P_GET_STR(var) FString var; Stack.Step(Stack.Object, &var);
#define P_GET_UBOOL_OPTX(var, def) UBOOL var = def; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT(var) FLOAT var = 0.f; Stack.Step(Stack.Object, &var);
#define P_GET_OBJECT(cls, var) cls *var = 0; Stack.Step(Stack.Object, &var);
#define P_GET_FLOAT_REF(var) FLOAT var##T = 0.f; Stack.StepRef(Stack.Object, &var##T); \
    if (GPropObject) GPropObject->NetDirty(GProperty); \
    FLOAT *var = GPropAddr ? reinterpret_cast<FLOAT *>(GPropAddr) : &var##T;
#define P_FINISH Stack.Code++;

#endif
