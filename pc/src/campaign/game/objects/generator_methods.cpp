// generator_methods.cpp -- AEGenerator: lights that depend on a generator
#include "../../script/script_frame.h"
#include "gameplay_object_light.h"
#include "generator.h"

// AEGenerator::execMakeAllFlicker: script native. Makes every light flicker that the generator
// feeds.
void AEGenerator::execMakeAllFlicker(FFrame &Stack, void *const Result)
{
    P_GET_UBOOL(B);
    P_FINISH;
    for (INT i = 0; i < PoweredObjects.Num(); i++)
        if (PoweredObjects(i))
            PoweredObjects(i)->MakeFlicker(B);
}
